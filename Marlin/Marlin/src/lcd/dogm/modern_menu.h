/** Ender 3 • encoder carousel and selection wheel. GPL-3.0-or-later */
#pragma once
#include "modern_info.h"
void menu_motion();
void menu_configuration();
void menu_advanced_settings();
void menu_advanced_velocity();
void menu_advanced_acceleration();
void menu_advanced_steps_per_mm();
void menu_info();
void menu_tune();

namespace Modern {
  static Modern::Icon row_icon(const char *label, char post) {
    using namespace Modern;
    if (post == LCD_STR_UPLEVEL[0]) return BACK;
    if (!strncmp_P(label,PSTR("Move "),5) || !strcmp_P(label,GET_TEXT(MSG_MOTION))) return MOVE;
    if (!strcmp_P(label,GET_TEXT(MSG_AUTO_HOME))) return HOME;
    if (!strcmp_P(label,GET_TEXT(MSG_DISABLE_STEPPERS))) return POWER;
    if (!strcmp_P(label,GET_TEXT(MSG_CONFIGURATION))) return CONFIG;
    if (!strcmp_P(label,GET_TEXT(MSG_TEMPERATURE))) return THERMO;
    if (!strcmp_P(label,GET_TEXT(MSG_INFO_MENU)) || !strcmp_P(label,GET_TEXT(MSG_INFO_PRINTER_MENU)) || !strcmp_P(label,GET_TEXT(MSG_INFO_BOARD_MENU))) return INFO;
    if (!strcmp_P(label,GET_TEXT(MSG_STORE_EEPROM))) return SAVE;
    if (!strcmp_P(label,GET_TEXT(MSG_LOAD_EEPROM)) || !strcmp_P(label,GET_TEXT(MSG_RESTORE_DEFAULTS))) return RESTORE;
    if (!strcmp_P(label,GET_TEXT(MSG_RELEASE_SD))) return EJECT_SD;
    if (!strcmp_P(label,GET_TEXT(MSG_MEDIA_MENU_SD)) || !strcmp_P(label,GET_TEXT(MSG_ATTACH_SD)) ||
        !strcmp_P(label,GET_TEXT(MSG_NO_MEDIA))) return SD;
    if (!strcmp_P(label,GET_TEXT(MSG_PAUSE_PRINT))) return PAUSE_ICON;
    if (!strcmp_P(label,GET_TEXT(MSG_STOP_PRINT))) return STOP_ICON;
    if (!strcmp_P(label,GET_TEXT(MSG_RESUME_PRINT))) return PLAY;
    return post == LCD_STR_ARROW_RIGHT[0] ? TUNE : ACTION;
  }

  static void symbol(Icon type, uint8_t x, uint8_t y) {
    static const uint16_t symbols[][16] PROGMEM = {
      // Status display, cross-axis motion, settings, microSD, information
      {0x0000,0x7ffe,0xffff,0xc003,0xc003,0xc3c3,0xc663,0xcc33,0xc993,0xc303,0xc003,0xffff,0x7ffe,0x0180,0x0ff0,0x0000},
      {0x0180,0x03c0,0x07e0,0x0990,0x0180,0x2184,0x6186,0xffff,0xffff,0x6186,0x2184,0x0180,0x0990,0x07e0,0x03c0,0x0180},
      {0x03c0,0x23c4,0x77ee,0x7c3e,0x381c,0x718e,0xe3c7,0xc663,0xc663,0xe3c7,0x718e,0x381c,0x7c3e,0x77ee,0x23c4,0x03c0},
      {0x07fc,0x0ffe,0x18da,0x30da,0x60da,0x60da,0x6006,0x6006,0x6006,0x6ff6,0x6ff6,0x6006,0x6006,0x6006,0x7ffe,0x3ffc},
      {0x07e0,0x1ff8,0x381c,0x6186,0x6186,0xc003,0xc003,0xc783,0xc183,0xc183,0xc183,0x67e6,0x6006,0x381c,0x1ff8,0x07e0},
      {0,0x0180,0x03c0,0x07e0,0x0ff0,0x1ff8,0x3ffc,0x7ffe,0xffff,0,0,0xffff,0xffff,0xffff,0,0}
    };
    const uint8_t idx=type==BACK ? 0 : type==MOVE ? 1 : type==CONFIG ? 2 : type==SD ? 3 : type==EJECT_SD ? 5 : 4;
    uint8_t glyph[32];
    for (uint8_t i=0;i<16;++i) {
      const uint16_t bits=pgm_read_word(&symbols[idx][i]);
      glyph[2*i]=bits>>8;
      glyph[2*i+1]=bits;
    }
    u8g.drawBitmap(x,y,2,16,glyph);
  }

  static FSTR_P section() {
    const screenFunc_t page=ui.currentScreen;
    if (page==menu_main) return marlin.printingIsPaused() ? F("PAUSED") : marlin.printJobOngoing() ? F("JOB CONTROL") : F("MAIN MENU");
    if (page==menu_info) return F("ABOUT");
    if (page==menu_configuration) return F("SETTINGS");
    if (page==menu_motion) return F("MOTION");
    if (page==menu_move) return F("MOVE AXIS");
    if (page==menu_tune) return F("TUNE JOB");
    if (page==menu_file_selector) return F("SD CARD");
    if (page==menu_advanced_settings) return F("ADVANCED");
    if (page==menu_advanced_velocity) return F("MAX SPEED");
    if (page==menu_advanced_acceleration) return F("ACCELERATION");
    if (page==menu_advanced_steps_per_mm) return F("STEPS/MM");
    return F("INCREMENT");
  }
  static int8_t offset;
  static bool carousel;
  static bool stepPage;
  static char axisTitle[22];

  static void heading() {
    if (ui.first_page) {
      static screenFunc_t last;
      static int8_t index;
      const uint8_t arriving=enter();
      carousel=ui.currentScreen==menu_main && !marlin.printJobOngoing() && !marlin.printingIsPaused() && !card.isFileOpen();
      if (ui.currentScreen!=last) {
        stepPage=false;
        offset=0;
      }
      else if (menuIndex!=index) offset=(menuIndex>index?1:-1)*(carousel?9:3);
      else offset/=3;
      if (arriving) offset=carousel?arriving:arriving/3;
      if (offset) ui.refresh(LCDVIEW_CALL_REDRAW_NEXT);
      index=menuIndex;
      last=ui.currentScreen;
    }
    if (!PAGE_CONTAINS(0,10)) return;
    u8g.setColorIndex(1);
    const uint8_t total=_MAX(1,screen_items-int(stepPage)), pos=menuIndex+1-int(stepPage);
    if (stepPage) text(3,1,axisTitle,false,79);
    else text(3,1,section());
    if (screen_items>0) {
      char page[10];
      sprintf_P(page,PSTR("%u/%u"),unsigned(pos),unsigned(total));
      const uint8_t x=126-width(page);
      text(x,1,page);
      if (x>88) {
        const uint8_t len=x-85;
        u8g.drawHLine(80,4,len);
        u8g.drawBox(80+(len-4)*(pos-1)/_MAX(1,total-1),2,4,5);
      }
    }
  }

  static void dock(int8_t delta, const char *label, Icon type) {
    if (delta==0 && PAGE_CONTAINS(49,63)) {
      center(0,51,128,label,true);
      if (menuIndex>0 && width(label,true)<110) chevron(1,53,true);
      if (menuIndex+1<screen_items && width(label,true)<110) chevron(123,53,false);
    }
    if (!PAGE_CONTAINS(11,44)) return;
    const int16_t x=64+(abs(delta)==2?27:32)*delta+offset;
    if (delta==0) {
      u8g.drawRBox(x-18,12,36,32,9);
      u8g.setColorIndex(0);
    }
    if (abs(delta)<=1) symbol(type,x-8,20);
    else if (abs(delta)==2 && x>=4 && x<=124) icon(type,x-4,24);
    u8g.setColorIndex(1);
  }

  static void item(const uint8_t row, bool selected, const char *label, char post,
                   const char *value=nullptr, bool file=false, bool folder=false) {
    if (!row) heading();
    const int8_t d=menuTopIndex+row-menuIndex;
    if (carousel) {
      if (abs(d)<=2) dock(d,label,row_icon(label,post));
      return;
    }
    if (abs(d)>1) return;
    if (selected && ui.currentScreen==menu_file_selector && screen_items==1 && PAGE_CONTAINS(54,63))
      center(0,55,128,card.isMounted()?F("EMPTY FOLDER"):F("NO SD CARD"));
    const uint8_t y=selected ? 24+offset : d<0 ? 13+offset : 55+_MIN(1,int(offset));
    if (!PAGE_CONTAINS(y,y+(selected?25:8))) return;
    u8g.setColorIndex(1);
    const bool back=post==LCD_STR_UPLEVEL[0];
    const Icon type=file ? (folder ? FOLDER : FILE_ICON) : value ? TUNE : row_icon(label,post);
    if (!selected) {
      // The neighboring rows are previews, never secondary selection targets.
      u8g.drawLine(4,y+3,7,y+(d<0?0:6));
      u8g.drawLine(7,y+(d<0?0:6),10,y+3);
      if (file) { lcd_moveto(16,y+7); lcd_put_u8str_max(label,108); }
      else {
        const uint8_t vx=value ? 125-_MIN(64U,width(value)) : 128;
        text(16,y,label,false,vx-2);
        if (value) text(vx,y,value);
      }
      return;
    }
    u8g.drawRBox(0,y,128,26,7);
    u8g.setColorIndex(0);
    if (file) {
      icon(type,4,y+4);
      text(16,y+4,folder?F("FOLDER"):F("G-CODE"));
      if (folder) chevron(116,y+4,false);
      else icon(PLAY,114,y+3);
      lcd_moveto(8,y+21); lcd_put_u8str_max(label,108);
    }
    else if (value) {
      const uint16_t vw=width(value,true);
      if (width(label)+vw<109) {
        text(6,y+10,label);
        const uint8_t vx=121-vw;
        u8g.drawRBox(vx-4,y+4,vw+8,18,4);
        u8g.setColorIndex(1);
        text(vx,y+9,value,true);
      }
      else {
        center(1,y+3,126,label);
        center(1,y+14,126,value,true);
      }
    }
    else {
      const bool wide=width(label)>105;
      if (!wide) {
        icon(type,6,y+9);
        if (post==LCD_STR_ARROW_RIGHT[0]) chevron(118,y+10,false);
      }
      if (back) {
        text(21,y+4,F("BACK TO"));
        text(21,y+14,label,width(label,true)<=104,125);
      }
      else if (wide) center(1,y+9,126,label,true);
      else center(16,y+9,100,label,true);
    }
    u8g.setColorIndex(1);
  }
}

void MenuItemBase::_draw(const bool sel,const uint8_t row,FSTR_P const ftpl,const char,const char post) {
  char label[LCD_WIDTH*LANG_CHARSIZE+3]={};
  expand_u8str(label,ftpl,itemIndex,itemStringC,itemStringF,LCD_WIDTH);
  if (label[0]==LCD_STR_REFRESH[0]) memmove(label,label+1,strlen(label));
  if (label[0]==LCD_STR_FOLDER[0]) strcpy_P(label,PSTR("Parent folder"));
  Modern::item(row,sel,label,post);
}

void MenuEditItemBase::draw(const bool sel, const uint8_t row, FSTR_P const ftpl,
                            const char * const inStr, const bool pgm) {
  char label[LCD_WIDTH*LANG_CHARSIZE+3]={}, value[24];
  expand_u8str(label,ftpl,itemIndex,itemStringC,itemStringF,LCD_WIDTH);
  if (pgm) strlcpy_P(value,inStr,sizeof(value));
  else strlcpy(value,inStr,sizeof(value));
  Modern::item(row,sel,label,' ',Modern::trim(value));
}

void MenuItem_sdbase::draw(const bool sel,const uint8_t row,FSTR_P const,CardReader &media,const bool isDir) {
  if (abs(menuTopIndex+row-menuIndex)>1) return;
  Modern::item(row,sel,ui.scrolled_filename(media,18,sel),' ',nullptr,true,isDir);
}

void MenuItem_static::draw(const uint8_t row,FSTR_P const ftpl,const uint8_t style,const char *vstr) {
  if (ui.currentScreen==menu_info_board || ui.currentScreen==menu_info_printer) {
    if (!row) Modern::sheet(ui.currentScreen==menu_info_board);
    return;
  }
  char label[LCD_WIDTH*LANG_CHARSIZE+3]={};
  if (ftpl) expand_u8str(label,ftpl,itemIndex,itemStringC,itemStringF,LCD_WIDTH);
  if (style & SS_INVERT) {
    if (!row) {
      Modern::heading();
      Modern::stepPage=true;
      strlcpy(Modern::axisTitle,label,sizeof(Modern::axisTitle));
    }
    return;
  }
  Modern::symbol(Modern::MOVE,56,10);
  Modern::center(0,33,128,label,true);
  if (vstr) Modern::center(0,48,128,vstr);
}
