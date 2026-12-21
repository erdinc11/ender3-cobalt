/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2020 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */

/**
 * lcd/dogm/marlinui_DOGM.h
 *
 * Implementation of the LCD display routines for a DOGM128 graphic display.
 * by STB for ErikZalm/Marlin. Common LCD 128x64 pixel graphic displays.
 *
 * Demonstrator: https://www.reprap.org/wiki/STB_Electronics
 * License: https://opensource.org/licenses/BSD-3-Clause
 *
 * With the use of:
 *  u8glib by Oliver Kraus
 *  https://github.com/olikraus/U8glib_Arduino
 *  License: https://opensource.org/licenses/BSD-3-Clause
 */

#include "../../inc/MarlinConfigPre.h"

#if HAS_MARLINUI_U8GLIB

#include "marlinui_DOGM.h"
#include "u8g_fontutf8.h"

#if ENABLED(SHOW_BOOTSCREEN)
  #include "dogm_Bootscreen.h"
#endif

#include "../lcdprint.h"
#include "../../libs/numtostr.h"
#include "../marlinui.h"

#include "../../sd/cardreader.h"
#include "../../module/temperature.h"
#include "../../module/printcounter.h"
#include "../../MarlinCore.h"

#if HAS_MEDIA
  #include "../../libs/duration_t.h"
#endif

#if ENABLED(AUTO_BED_LEVELING_UBL)
  #include "../../feature/bedlevel/bedlevel.h"
#endif

/**
 * Include all needed font files
 * (See https://marlinfw.org/docs/development/fonts.html)
 */
#include "fontdata/fontdata_ISO10646_1.h"
#if ENABLED(USE_SMALL_INFOFONT)
  #include "fontdata/fontdata_6x9_marlin.h"
  #define FONT_STATUSMENU_NAME u8g_font_6x9
#else
  #define FONT_STATUSMENU_NAME MENU_FONT_NAME
#endif

U8G_CLASS u8g;

#include "modern.h"

#include LANGUAGE_DATA_INCL(LCD_LANGUAGE)
#ifdef LCD_LANGUAGE_2
  #include LANGUAGE_DATA_INCL(LCD_LANGUAGE_2)
#endif
#ifdef LCD_LANGUAGE_3
  #include LANGUAGE_DATA_INCL(LCD_LANGUAGE_3)
#endif
#ifdef LCD_LANGUAGE_4
  #include LANGUAGE_DATA_INCL(LCD_LANGUAGE_4)
#endif
#ifdef LCD_LANGUAGE_5
  #include LANGUAGE_DATA_INCL(LCD_LANGUAGE_5)
#endif

#if HAS_LCD_CONTRAST
  void MarlinUI::_set_contrast() { u8g.setContrast(contrast); }
#endif

void MarlinUI::set_font(const MarlinFont font_nr) {
  static char currentfont = 0;
  if (font_nr != currentfont) {
    switch ((currentfont = font_nr)) {
      case FONT_STATUSMENU : u8g.setFont(FONT_STATUSMENU_NAME); break;
      case FONT_EDIT       : u8g.setFont(EDIT_FONT_NAME);       break;
      default:
      case FONT_MENU       : u8g.setFont(MENU_FONT_NAME);       break;
    }
  }
}

bool MarlinUI::detected() { return true; }

#if ENABLED(SHOW_BOOTSCREEN)

  #if ENABLED(SHOW_CUSTOM_BOOTSCREEN)
    // Animate the supplied 72x45 bitmap within the original two-second budget.
    // Absolute deadlines include LCD transfer time.
    struct Pose { uint16_t until; int8_t lift, look; uint8_t aperture, arms; };
    static const Pose poses[] PROGMEM = {
      { 110,-3, 0,1, 0}, { 190, 1, 0,5, 0}, { 360, 0, 0,9, 0},
      { 440, 0,-3,8, 0}, { 650, 0,-6,9, 0}, { 725, 0, 0,2, 0},
      { 800, 0, 3,8, 0}, {1010, 0, 6,9, 0}, {1110, 0, 0,9, 0},
      {1190,-4, 0,2, 0}, {1260, 3, 0,7, 6}, {1340, 9, 0,9,12},
      {1440,11, 0,9,15}, {1510, 9, 0,9,12}, {1580, 3, 0,9, 6},
      {1640,-3, 0,2, 0}, {1710, 1, 0,6, 0}, {1780, 0, 3,9, 0},
      {1850, 0, 5,9, 0}, {1920, 0, 4,9, 0}, {2000, 0, 3,9, 0}
    };
    void MarlinUI::draw_custom_bootscreen(const uint8_t frame/*=0*/) {
      Pose p;
      memcpy_P(&p, &poses[frame], sizeof(p));
      const uint8_t y = 11 - p.lift;
      const uint8_t x0 = frame<17 ? 28 : frame==17 ? 21 : frame==18 ? 10 : frame==19 ? 4 : 2;
      u8g.setColorIndex(1);
      u8g.drawBitmapP(x0,y,9,45,custom_start_bmp);
      // Restore the face before cutting the new eye positions.
      u8g.drawBox(x0+18,y+9,36,9);
      u8g.setColorIndex(0);
      for (uint8_t x=x0+18; x<=x0+51; x+=33) {
        const uint8_t w = p.aperture < 4 ? 7 : 3;
        u8g.drawBox(x+p.look-(w-3)/2,y+9+(9-p.aperture)/2,w,p.aperture);
      }
      if (p.lift < 0) u8g.drawBox(x0,56,72,5);
      if (p.arms) {
        u8g.drawBox(x0,y+18,9,9);
        u8g.drawBox(x0+63,y+18,9,9);
        u8g.setColorIndex(1);
        u8g.drawBox(x0,y+18-p.arms,9,9);
        u8g.drawBox(x0+63,y+18-p.arms,9,9);
      }
      u8g.setColorIndex(1);
      const uint8_t span = 22 - _MAX(p.lift,0);
      u8g.drawHLine(x0+36-span,59,span*2);
      if (frame>=18) {
        const uint8_t left = frame==18 ? 111 : frame==19 ? 87 : 77;
        Modern::text(left,20,F("ENDER 3"),true);
        Modern::text(left+1,35,F("PLOTTER"));
        u8g.drawHLine(left,14,126-left);
        u8g.drawHLine(left,47,126-left);
      }
      if (p.lift > 4) {
        const uint8_t r = p.lift > 10 ? 3 : 1;
        u8g.drawHLine(16-r,22,2*r+1); u8g.drawVLine(16,22-r,2*r+1);
        u8g.drawHLine(111-r,34,2*r+1); u8g.drawVLine(111,34-r,2*r+1);
      }
    }

    void MarlinUI::show_custom_bootscreen() {
      const millis_t start = millis();
      for (uint8_t i=0;i<COUNT(poses);++i) {
        const millis_t end = start + pgm_read_word(&poses[i].until);
        if (i < COUNT(poses)-1 && ELAPSED(millis(),end)) continue;
        u8g.firstPage();
        do { draw_custom_bootscreen(i); } while (u8g.nextPage());
        const millis_t now = millis();
        if (PENDING(now,end)) safe_delay(end-now);
      }
    }
  #endif // SHOW_CUSTOM_BOOTSCREEN

  // Two-part needed to display all info
  constexpr bool two_part = ((LCD_PIXEL_HEIGHT) - (START_BMPHEIGHT)) < ((MENU_FONT_ASCENT) * 2);
  constexpr uint8_t bootscreen_pages = 1 + two_part;

  // Draw the static Marlin bootscreen from a u8g loop
  // or the animated boot screen within its own u8g loop
  void MarlinUI::draw_marlin_bootscreen(const bool line2/*=false*/) {

    // Determine text space needed
    constexpr u8g_uint_t text_width_1 = u8g_uint_t((sizeof(SHORT_BUILD_VERSION) - 1) * (MENU_FONT_WIDTH)),
                         text_width_2 = u8g_uint_t((sizeof(MARLIN_WEBSITE_URL) - 1) * (MENU_FONT_WIDTH)),
                         text_max_width = _MAX(text_width_1, text_width_2),
                         text_total_height = (MENU_FONT_HEIGHT) * 2,
                         width = LCD_PIXEL_WIDTH, height = LCD_PIXEL_HEIGHT,
                         rspace = width - u8g_uint_t(START_BMPWIDTH);

    u8g_int_t offx, offy, txt_base, txt_offx_1, txt_offx_2;

    // Can the text fit to the right of the bitmap?
    if (text_max_width < rspace) {
      constexpr uint8_t inter = (width - text_max_width - uint8_t(START_BMPWIDTH)) / 3;  // Evenly distribute horizontal space
      offx = inter;                             // First the boot logo...
      offy = (height - (START_BMPHEIGHT)) / 2;  // ...V-aligned in the full height
      txt_offx_1 = txt_offx_2 = inter + (START_BMPWIDTH) + inter; // Text right of the bitmap
      txt_base = (height + MENU_FONT_ASCENT + text_total_height - (MENU_FONT_HEIGHT)) / 2; // Text vertical center
    }
    else {
      constexpr uint8_t inter = (height - text_total_height - uint8_t(START_BMPHEIGHT)) / 3; // Evenly distribute vertical space
      offx = rspace / 2;                        // Center the boot logo in the whole space
      offy = inter;                             // V-align boot logo proportionally
      txt_offx_1 = (width - text_width_1) / 2;  // Text 1 centered
      txt_offx_2 = (width - text_width_2) / 2;  // Text 2 centered
      txt_base = offy + START_BMPHEIGHT + offy + text_total_height - (MENU_FONT_DESCENT);   // Even spacing looks best
    }
    NOLESS(offx, 0);
    NOLESS(offy, 0);

    auto _draw_bootscreen_bmp = [&](const uint8_t *bitmap) {
      u8g.drawBitmapP(offx, offy, START_BMP_BYTEWIDTH, START_BMPHEIGHT, bitmap);
      set_font(FONT_MENU);
      if (!two_part || !line2) lcd_put_u8str(txt_offx_1, txt_base - (MENU_FONT_HEIGHT), F(SHORT_BUILD_VERSION));
      if (!two_part || line2) lcd_put_u8str(txt_offx_2, txt_base, F(MARLIN_WEBSITE_URL));
    };

    auto draw_bootscreen_bmp = [&](const uint8_t *bitmap) {
      u8g.firstPage(); do { _draw_bootscreen_bmp(bitmap); } while (u8g.nextPage());
    };

    #if DISABLED(BOOT_MARLIN_LOGO_ANIMATED)
      draw_bootscreen_bmp(start_bmp);
    #else
      constexpr millis_t frame_time = MARLIN_BOOTSCREEN_FRAME_TIME;
      for (uint8_t f = 0; f < COUNT(marlin_bootscreen_animation); ++f) {
        draw_bootscreen_bmp((uint8_t*)pgm_read_ptr(&marlin_bootscreen_animation[f]));
        if (frame_time) safe_delay(frame_time);
      }
    #endif
  }

  // Show the Marlin bootscreen, with the u8g loop and delays
  void MarlinUI::show_marlin_bootscreen() {
    for (uint8_t q = bootscreen_pages; q--;) {
      draw_marlin_bootscreen(q == 0);
      if (q) safe_delay((BOOTSCREEN_TIMEOUT) / bootscreen_pages);
    }
  }

  void MarlinUI::show_bootscreen() {
    #if ENABLED(SHOW_CUSTOM_BOOTSCREEN)
      show_custom_bootscreen();
    #else
      show_marlin_bootscreen();
    #endif
  }

  void MarlinUI::bootscreen_completion(const millis_t sofar) {
    if ((BOOTSCREEN_TIMEOUT) / bootscreen_pages > sofar) safe_delay((BOOTSCREEN_TIMEOUT) / bootscreen_pages - sofar);
  }

#endif // SHOW_BOOTSCREEN

#if ENABLED(LIGHTWEIGHT_UI)
  #include "status_screen_lite_ST7920.h"
#endif

// Initialize or re-initialize the LCD
void MarlinUI::init_lcd() {

  static bool did_init_u8g = false;
  if (!did_init_u8g) {
    u8g.init(U8G_PARAM);
    did_init_u8g = true;
  }

  #if PIN_EXISTS(LCD_PWR)
    OUT_WRITE(LCD_PWR_PIN, LOW);
  #endif

  #if PIN_EXISTS(LCD_BACKLIGHT)
    OUT_WRITE(LCD_BACKLIGHT_PIN, DISABLED(DELAYED_BACKLIGHT_INIT)); // Illuminate after reset or right away
  #endif

  #if ANY(MKS_12864OLED, MKS_12864OLED_SSD1306, FYSETC_242_OLED_12864, ZONESTAR_12864OLED, K3D_242_OLED_CONTROLLER)

    #if defined(LCD_PINS_DC) && LCD_PINS_DC >= 0
      #if IS_I2C_LCD
        I2C_TypeDef *i2cInstance1 = (I2C_TypeDef *)pinmap_peripheral(digitalPinToPinName(DOGLCD_SDA_PIN), PinMap_I2C_SDA);
        I2C_TypeDef *i2cInstance2 = (I2C_TypeDef *)pinmap_peripheral(digitalPinToPinName(DOGLCD_SCL_PIN), PinMap_I2C_SCL);
        const bool isSoftI2C = !(i2cInstance1 && (i2cInstance1 == i2cInstance2)); // Using software I2C driver for LCD
      #else
        constexpr bool isSoftI2C = false;
      #endif
      if (!isSoftI2C) SET_OUTPUT(LCD_PINS_DC);  // For these LCDs, set as output if not using software I2C driver
    #endif

    #ifndef LCD_RESET_PIN
      #define LCD_RESET_PIN LCD_PINS_RS
    #endif

  #endif

  #if PIN_EXISTS(LCD_RESET)
    // Perform a clean hardware reset with needed delays
    OUT_WRITE(LCD_RESET_PIN, LOW);
    hal.delay_ms(5);
    WRITE(LCD_RESET_PIN, HIGH);
    hal.delay_ms(5);
    u8g.begin();
  #endif

  #if PIN_EXISTS(LCD_BACKLIGHT) && ENABLED(DELAYED_BACKLIGHT_INIT)
    WRITE(LCD_BACKLIGHT_PIN, HIGH);
  #endif

  TERN_(HAS_LCD_CONTRAST, refresh_contrast());

  #if LCD_SCREEN_ROTATE == 90
    u8g.setRot90();
  #elif LCD_SCREEN_ROTATE == 180
    u8g.setRot180();
  #elif LCD_SCREEN_ROTATE == 270
    u8g.setRot270();
  #endif

  update_language_font();
}

void MarlinUI::update_language_font() {
  #if HAS_MULTI_LANGUAGE
    switch (language) {
      default: uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE), COUNT(LANG_FONT_INFO(LCD_LANGUAGE))); break;
      #ifdef LCD_LANGUAGE_2
        case 1: uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE_2), COUNT(LANG_FONT_INFO(LCD_LANGUAGE_2))); break;
      #endif
      #ifdef LCD_LANGUAGE_3
        case 2: uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE_3), COUNT(LANG_FONT_INFO(LCD_LANGUAGE_3))); break;
      #endif
      #ifdef LCD_LANGUAGE_4
        case 3: uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE_4), COUNT(LANG_FONT_INFO(LCD_LANGUAGE_4))); break;
      #endif
      #ifdef LCD_LANGUAGE_5
        case 4: uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE_5), COUNT(LANG_FONT_INFO(LCD_LANGUAGE_5))); break;
      #endif
    }
  #else
    uxg_SetUtf8Fonts(LANG_FONT_INFO(LCD_LANGUAGE), COUNT(LANG_FONT_INFO(LCD_LANGUAGE)));
  #endif
}

// The kill screen is displayed for unrecoverable conditions
void MarlinUI::draw_kill_screen() {
  TERN_(LIGHTWEIGHT_UI, ST7920_Lite_Status_Screen::clear_text_buffer());
  const FSTR_P halted = GET_TEXT_F(MSG_HALTED), reset = GET_TEXT_F(MSG_PLEASE_RESET);
  u8g.firstPage();
  do {
    set_font(FONT_MENU);
    u8g.setColorIndex(1);
    u8g.drawRBox(0,0,128,15,3);
    u8g.setColorIndex(0);
    Modern::icon(Modern::WARN,4,3);
    Modern::center(14,3,114,halted,true);
    u8g.setColorIndex(1);
    uint8_t x=0,y=1;
    wrap_string(x,y,status_message);
    Modern::center(0,54,128,reset,true);
  } while (u8g.nextPage());
}

// Erase the LCD contents by drawing an empty box.
void MarlinUI::clear_lcd() {
  u8g.setColorIndex(0);
  u8g.firstPage();
  do {
    u8g.drawBox(0, 0, u8g.getWidth(), u8g.getHeight());
  } while (u8g.nextPage());
  u8g.setColorIndex(1);
}

// U8G displays are drawn over multiple loops so must do their own clearing.
void MarlinUI::clear_for_drawing() {
  // Automatically cleared by Picture Loop
}

#if HAS_DISPLAY_SLEEP
  static bool asleep = false;
  bool MarlinUI::display_is_asleep() { return asleep; }
  void MarlinUI::sleep_display(const bool sleep/*=true*/) {
    if (asleep != sleep) {
      sleep ? u8g.sleepOn() : u8g.sleepOff();
      asleep = sleep;
    }
  }
#endif

#if HAS_LCD_BRIGHTNESS

  void MarlinUI::_set_brightness() {
    #if PIN_EXISTS(TFT_BACKLIGHT)
      if (PWM_PIN(TFT_BACKLIGHT_PIN))
        analogWrite(pin_t(TFT_BACKLIGHT_PIN), backlight ? brightness : 0);
    #endif
  }

#endif

#if HAS_MARLINUI_MENU

  #include "../menu/menu.h"

  u8g_uint_t row_y1, row_y2;

  #if ENABLED(ADVANCED_PAUSE_FEATURE)

    void MarlinUI::draw_hotend_status(const uint8_t row, const uint8_t extruder) {
      u8g_uint_t y1 = row * (MENU_FONT_HEIGHT) + 1, y2 = y1 + MENU_FONT_HEIGHT - 1;

      if (!PAGE_CONTAINS(y1 + 1, y2 + 2)) return;

      lcd_put_lchar(LCD_PIXEL_WIDTH - 11 * (MENU_FONT_WIDTH), y2, 'E');
      lcd_put_lchar((char)('1' + extruder));
      lcd_put_lchar(' ');
      lcd_put_u8str(i16tostr3rj(thermalManager.wholeDegHotend(extruder)));
      lcd_put_lchar('/');

      if (get_blink() || !thermalManager.heater_idle[extruder].timed_out)
        lcd_put_u8str(i16tostr3rj(thermalManager.degTargetHotend(extruder)));
    }

  #endif // ADVANCED_PAUSE_FEATURE

  #include "modern_menu.h"

  void MenuEditItemBase::draw_edit_screen(FSTR_P const ftpl, const char * const value) {
    ui.encoder_direction_normal();
    using namespace Modern;
    char label[LCD_WIDTH*LANG_CHARSIZE+3]={};
    expand_u8str(label,ftpl,itemIndex,itemStringC,itemStringF,LCD_WIDTH);
    const bool move=ui.currentScreen==ui.manual_move.screen_ptr;
    char saved[24];
    if (value) strlcpy(saved,value,sizeof(saved));
    // A display repaint must not fire live edit callbacks. Edit screens
    // redraw only when the original encoder code requests them.
    u8g.setColorIndex(1);
    if (PAGE_CONTAINS(0,13)) {
      icon(move?MOVE:TUNE,2,3);
      text(15,3,move?F("JOG"):F("ADJUST"));
      if (move) {
        char amount[14];
        const char *step=trim(ftostr52sp(ui.manual_move.menu_scale));
        strlcpy(amount,step,sizeof(amount));
        uint8_t n=strlen(amount);
        while(n && amount[n-1]==' ') amount[--n]=0;
        text(110-width(amount),3,amount);
        text(115,3,F("MM"));
      }
      else icon(CONFIG,117,3);
    }
    if (!value) return;
    const char *s=trim(saved);
    const uint8_t w=numberWidth(s);
    if (PAGE_CONTAINS(15,47)) {
      u8g.drawRBox(1,15,126,32,7);
      u8g.setColorIndex(0);
      center(2,18,124,label);
      if (w) number(65-w/2,29,s);
      else center(3,31,122,s,true);
      u8g.setColorIndex(1);
    }
    if (PAGE_CONTAINS(49,63)) {
      u8g.drawHLine(2,56,7);
      u8g.drawHLine(119,56,7); u8g.drawVLine(122,53,7);
      if (!move && ftpl==editLabel && maxEditValue>0) {
        const uint8_t progress=uint32_t(_MIN(ui.encoderPosition,uint32_t(maxEditValue)))*90UL/maxEditValue;
        u8g.drawHLine(17,56,94);
        if (progress) u8g.drawBox(17,55,progress,3);
        u8g.drawRBox(15+progress,52,7,9,2);
      }
      else {
        // Manual motion has no fixed edit range. Track the last digit of
        // the actual position, not encoderPosition (reset after each jog).
        uint8_t phase=0;
        for (const char *p=s;*p;p++) if (*p>='0' && *p<='9') phase=(phase*10+*p-'0')%16;
        for (uint8_t x=16;x<=112;x+=4)
          u8g.drawVLine(x,55,((x+phase)%16<4)?7:3);
        for (uint8_t i=0;i<4;++i) u8g.drawHLine(61+i,49+i,7-2*i);
      }
    }
  }

  static void option(uint8_t x,uint8_t w,FSTR_P label,bool selected) {
    if (!label || !PAGE_CONTAINS(46,63)) return;
    if (selected) {
      u8g.drawRBox(x,46,w,17,6);
      u8g.setColorIndex(0);
    }
    Modern::center(x,50,w,label,true);
    u8g.setColorIndex(1);
  }

  void MenuItem_confirm::draw_select_screen(FSTR_P const yes,FSTR_P const no,const bool yesno,FSTR_P const fpre,const char * const string,FSTR_P const fsuf) {
    using namespace Modern;
    const uint8_t shift=enter()/3;
    const uint8_t a=fpre?utf8_strlen(fpre):0, b=string?utf8_strlen(string):0, c=fsuf?utf8_strlen(fsuf):0;
    char title[32]={};
    if (fpre) strlcpy_P(title,FTOP(fpre),sizeof(title));
    const bool filename=!strcmp_P(title,GET_TEXT(MSG_START_PRINT));
    if (a<=21 && (b || a+c<=21)) {
      icon(filename ? FILE_ICON : WARN,2,2);
      text(15,2,filename?F("SD CARD"):F("CONFIRM"));
      u8g.drawHLine(63,5,62);
      if (!b && fsuf) strlcat_P(title,FTOP(fsuf),sizeof(title));
      center(0,(b?15:22)+shift,128,title,true);
      if (b) {
        if (b+c<=21 && !filename) {
          strlcpy(title,string,sizeof(title));
          if (fsuf) strlcat_P(title,FTOP(fsuf),sizeof(title));
          center(0,31+shift,128,title);
        }
        else {
          uint8_t pos=0;
          if (b>21) {
            static millis_t began;
            static uint8_t index;
            if (ui.first_page) {
              if (shift==3) began=millis();
              const uint16_t tick=((millis()-began)/400UL)%(b-15);
              index=constrain(int(tick)-3,0,int(b)-21);
            }
            pos=index;
            ui.refresh(LCDVIEW_CALL_REDRAW_NEXT);
          }
          lcd_moveto(b>21 ? 1 : 64-3*b,38);
          lcd_put_u8str_max(string+utf8_byte_pos_by_char_num(string,pos),126);
        }
      }
    }
    else ui.draw_select_screen_prompt(fpre,string,fsuf);
    const uint8_t split=no && yes ? _MAX(24,_MIN(100,64+3*(int(utf8_strlen(no))-int(utf8_strlen(yes))))) : 64;
    option(1,split-2,no,!yesno);
    option(split+1,126-split,yes,yesno);
  }

  #if ENABLED(AUTO_BED_LEVELING_UBL)

    /**
     * UBL LCD "radar" map data
     */
    #define MAP_UPPER_LEFT_CORNER_X 35  // These probably should be moved to the .h file  But for now,
    #define MAP_UPPER_LEFT_CORNER_Y  8  // it is easier to play with things having them here
    #define MAP_MAX_PIXELS_X        53
    #define MAP_MAX_PIXELS_Y        49

    void MarlinUI::ubl_plot(const uint8_t x_plot, const uint8_t y_plot) {
      // Scale the box pixels appropriately
      u8g_uint_t x_map_pixels = ((MAP_MAX_PIXELS_X - 4) / (GRID_MAX_POINTS_X)) * (GRID_MAX_POINTS_X),
                 y_map_pixels = ((MAP_MAX_PIXELS_Y - 4) / (GRID_MAX_POINTS_Y)) * (GRID_MAX_POINTS_Y),

              pixels_per_x_mesh_pnt = x_map_pixels / (GRID_MAX_POINTS_X),
              pixels_per_y_mesh_pnt = y_map_pixels / (GRID_MAX_POINTS_Y),

              x_offset = MAP_UPPER_LEFT_CORNER_X + 1 + (MAP_MAX_PIXELS_X - x_map_pixels - 2) / 2,
              y_offset = MAP_UPPER_LEFT_CORNER_Y + 1 + (MAP_MAX_PIXELS_Y - y_map_pixels - 2) / 2;

      // Clear the Mesh Map

      if (PAGE_CONTAINS(y_offset - 2, y_offset + y_map_pixels + 4)) {
        u8g.setColorIndex(1);  // First draw the bigger box in White so we have a border around the mesh map box
        u8g.drawBox(x_offset - 2, y_offset - 2, x_map_pixels + 4, y_map_pixels + 4);
        if (PAGE_CONTAINS(y_offset, y_offset + y_map_pixels)) {
          u8g.setColorIndex(0);  // Now actually clear the mesh map box
          u8g.drawBox(x_offset, y_offset, x_map_pixels, y_map_pixels);
        }
      }

      // Display Mesh Point Locations

      u8g.setColorIndex(1);
      const u8g_uint_t sx = x_offset + pixels_per_x_mesh_pnt / 2;
            u8g_uint_t  y = y_offset + pixels_per_y_mesh_pnt / 2;
      for (uint8_t j = 0; j < (GRID_MAX_POINTS_Y); j++, y += pixels_per_y_mesh_pnt)
        if (PAGE_CONTAINS(y, y))
          for (uint8_t i = 0, x = sx; i < (GRID_MAX_POINTS_X); i++, x += pixels_per_x_mesh_pnt)
            u8g.drawBox(x, y, 1, 1);

      // Fill in the Specified Mesh Point

      const uint8_t y_plot_inv = (GRID_MAX_POINTS_Y) - 1 - y_plot;  // The origin is typically in the lower right corner.  We need to
                                                                    // invert the Y to get it to plot in the right location.

      const u8g_uint_t by = y_offset + y_plot_inv * pixels_per_y_mesh_pnt;
      if (PAGE_CONTAINS(by, by + pixels_per_y_mesh_pnt))
        u8g.drawBox(
          x_offset + x_plot * pixels_per_x_mesh_pnt, by,
          pixels_per_x_mesh_pnt, pixels_per_y_mesh_pnt
        );

      // Put Relevant Text on Display

      // Show X and Y positions at top of screen
      u8g.setColorIndex(1);
      if (PAGE_UNDER(7)) {
        const xy_pos_t pos = { bedlevel.get_mesh_x(x_plot), bedlevel.get_mesh_y(y_plot) },
                       lpos = pos.asLogical();
        lcd_put_u8str_P(5, 7, X_LBL);
        lcd_put_u8str(ftostr52(lpos.x));
        lcd_put_u8str_P(74, 7, Y_LBL);
        lcd_put_u8str(ftostr52(lpos.y));
      }

      // Print plot position
      if (PAGE_CONTAINS(LCD_PIXEL_HEIGHT - (INFO_FONT_HEIGHT - 1), LCD_PIXEL_HEIGHT)) {
        lcd_put_lchar(5, LCD_PIXEL_HEIGHT, '(');
        u8g.print(x_plot);
        lcd_put_lchar(',');
        u8g.print(y_plot);
        lcd_put_lchar(')');

        // Show the location value
        lcd_put_u8str_P(74, LCD_PIXEL_HEIGHT, Z_LBL);
        if (!isnan(bedlevel.z_values[x_plot][y_plot]))
          lcd_put_u8str(ftostr43sign(bedlevel.z_values[x_plot][y_plot]));
        else
          lcd_put_u8str(F(" -----"));
      }

    }

  #endif // AUTO_BED_LEVELING_UBL

  #if ANY(BABYSTEP_GFX_OVERLAY, MESH_EDIT_GFX_OVERLAY)

    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wdeprecated-declarations"

    //
    // Draw knob rotation => Z motion key for:
    //  - menu.cpp:lcd_babystep_zoffset
    //  - menu_ubl.cpp:_lcd_mesh_fine_tune
    //

    const unsigned char cw_bmp[] PROGMEM = {
      B00000000,B11111110,B00000000,
      B00000011,B11111111,B10000000,
      B00000111,B11000111,B11000000,
      B00000111,B00000001,B11100000,
      B00000000,B00000000,B11100000,
      B00000000,B00000000,B11110000,
      B00000000,B00000000,B01110000,
      B00000100,B00000000,B01110000,
      B00001110,B00000000,B01110000,
      B00011111,B00000000,B01110000,
      B00111111,B10000000,B11110000,
      B00001110,B00000000,B11100000,
      B00001111,B00000001,B11100000,
      B00000111,B11000111,B11000000,
      B00000011,B11111111,B10000000,
      B00000000,B11111110,B00000000
    };

    const unsigned char ccw_bmp[] PROGMEM = {
      B00000000,B11111110,B00000000,
      B00000011,B11111111,B10000000,
      B00000111,B11000111,B11000000,
      B00001111,B00000001,B11100000,
      B00001110,B00000000,B11100000,
      B00111111,B10000000,B11110000,
      B00011111,B00000000,B01110000,
      B00001110,B00000000,B01110000,
      B00000100,B00000000,B01110000,
      B00000000,B00000000,B01110000,
      B00000000,B00000000,B11110000,
      B00000000,B00000000,B11100000,
      B00000111,B00000001,B11100000,
      B00000111,B11000111,B11000000,
      B00000011,B11111111,B10000000,
      B00000000,B11111110,B00000000
    };

    const unsigned char up_arrow_bmp[] PROGMEM = {
      B00000100,B00000000,
      B00001110,B00000000,
      B00011111,B00000000,
      B00111111,B10000000,
      B01111111,B11000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000
    };

    const unsigned char down_arrow_bmp[] PROGMEM = {
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B00001110,B00000000,
      B01111111,B11000000,
      B00111111,B10000000,
      B00011111,B00000000,
      B00001110,B00000000,
      B00000100,B00000000
    };

    const unsigned char offset_bedline_bmp[] PROGMEM = {
      B11111111,B11111111,B11111111
    };

    const unsigned char nozzle_bmp[] PROGMEM = {
      B01111111,B10000000,
      B11111111,B11000000,
      B11111111,B11000000,
      B11111111,B11000000,
      B01111111,B10000000,
      B01111111,B10000000,
      B11111111,B11000000,
      B11111111,B11000000,
      B11111111,B11000000,
      B00111111,B00000000,
      B00011110,B00000000,
      B00001100,B00000000
    };

    #pragma GCC diagnostic pop

    void MarlinUI::zoffset_overlay(const int8_t dir) {
      const unsigned char *rot_up = TERN(OVERLAY_GFX_REVERSE, ccw_bmp,  cw_bmp),
                        *rot_down = TERN(OVERLAY_GFX_REVERSE,  cw_bmp, ccw_bmp);

      const int left = TERN(USE_BIG_EDIT_FONT,  0,  5),
               right = TERN(USE_BIG_EDIT_FONT, 45, 90),
              nozzle = TERN(USE_BIG_EDIT_FONT, 95, 60);

      // Draw nozzle lowered or raised according to direction moved
      if (PAGE_CONTAINS( 3, 16)) u8g.drawBitmapP(nozzle + 6,  4 - dir, 2, 12, nozzle_bmp);
      if (PAGE_CONTAINS(20, 20)) u8g.drawBitmapP(nozzle + 0, 20      , 3,  1, offset_bedline_bmp);

      // Draw cw/ccw indicator and up/down arrows.
      if (PAGE_CONTAINS(47, 62)) {
        u8g.drawBitmapP(right +  0, 48 - dir, 2, 13, up_arrow_bmp);
        u8g.drawBitmapP(left  +  0, 49 - dir, 2, 13, down_arrow_bmp);
        u8g.drawBitmapP(left  + 13, 47      , 3, 16, rot_down);
        u8g.drawBitmapP(right + 13, 47      , 3, 16, rot_up);
      }
    }

  #endif // BABYSTEP_GFX_OVERLAY || MESH_EDIT_GFX_OVERLAY

#endif // HAS_MARLINUI_MENU

#endif // HAS_MARLINUI_U8GLIB
