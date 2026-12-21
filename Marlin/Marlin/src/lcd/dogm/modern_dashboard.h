/** 128x64 plotter screen. GPL-3.0-or-later */
#pragma once
#include "modern.h"
#include "machine.h"

namespace Modern {
  enum Mode : uint8_t { IDLE, RUN, HOLD };
  struct Scene {
    Mode mode;
    bool blink, fromSD, mounted;
    uint8_t pct, frame, pen, bed, fan, offset;
    uint16_t rate;
    char axis[3][8], elapsed[14];
  };

  inline void snapshot(Scene &s) {
    s.blink = ui.get_blink();
    s.fromSD = card.isFileOpen();
    s.mounted = card.isMounted();
    const Mode before = s.mode;
    s.mode = marlin.printingIsPaused() ? HOLD : marlin.printJobOngoing() ? RUN : IDLE;
    s.pct = _MIN(100,ui.get_progress_percent());
    s.rate = motion.feedrate_percentage;
    s.fan = Fan::pwmToPercent(fans[0].speed);
    const xyz_pos_t p=motion.position.asLogical();
    for (uint8_t i=0;i<3;++i) {
      const AxisEnum a=AxisEnum(i);
      char *field=s.axis[i];
      const char *val = i==2 ? ftostr52sp(p[a]) : ftostr4sign(p[a]);
      strcpy(field,trim(val));
      for (uint8_t k=strlen(field); k && field[k-1]==' '; --k) field[k-1]=0;
      if (!s.blink && motion.axis_should_home(a)) {
        for (char *v=field; *v; ++v) if (*v > '.') *v='?';
      }
      else if (!s.blink && NONE(HOME_AFTER_DEACTIVATE,DISABLE_REDUCED_ACCURACY_WARNING) && !motion.axis_is_trusted(a))
        field[0]=0;
    }
    if (s.mode == IDLE) {
      // The last frame is the working view, without its moving parts.
      constexpr uint8_t n=COUNT(plotter)-2;
      static uint8_t turn=0;
      s.frame=turn<=n ? turn : 2*n-turn;
      if (++turn>=2*n) turn=0;
    }
    else {
      s.frame=COUNT(plotter)-1;
      if (s.mode!=HOLD || before!=HOLD) {
        // The model reflects Marlin's logical position, not a timed motion script.
        s.pen=uint16_t(constrain(int16_t(p.x),0,X_BED_SIZE))*20U/X_BED_SIZE;
        s.bed=uint16_t(constrain(int16_t(p.y),0,Y_BED_SIZE))*6U/Y_BED_SIZE;
      }
      const duration_t t=print_job_timer.duration();
      t.toDigital(s.elapsed,t.value>=86400UL);
      if (s.fromSD && s.elapsed[2]=='\'') s.elapsed[2]=':';
    }
  }

  inline void carriage(const Scene &s) {
    // Oblique projection of the Y bed (one pixel up for two right).
    const uint8_t u=23+s.bed, v=35-s.bed/2;
    for (int8_t i=-5;i<=5;++i) {
      const uint8_t w=21-abs(i)*3;
      u8g.setColorIndex(0); u8g.drawHLine(u-w,v+i,w*2);
      u8g.setColorIndex(1);
      u8g.drawPixel(u-w,v+i); u8g.drawPixel(u+w,v+i);
      if (abs(i)==5) u8g.drawHLine(u-w,v+i,w*2);
      if (i>=0) u8g.drawHLine(u-w,v+i+1,3);
    }
    const uint8_t x=11+s.pen, y=21+s.pen/6;
    u8g.setColorIndex(0); u8g.drawBox(x-1,y-1,11,11);
    u8g.setColorIndex(1); u8g.drawBox(x,y,8,8);
    u8g.drawVLine(x+8,y+1,7);
    u8g.drawBox(x+3,y+8,3,2);
    u8g.drawVLine(x+4,y+10,3);
    u8g.setColorIndex(0);
    u8g.drawHLine(x+2,y+2,4); u8g.drawHLine(x+2,y+4,4);
    u8g.setColorIndex(1);
    if (s.mode==RUN) {
      for (uint8_t i=0; i<4;++i) u8g.drawPixel(x+4+i*2, v+2-i);
      if(s.blink) u8g.drawHLine(x+3,v+2,3);
    }
    else {
      u8g.setColorIndex(0); u8g.drawRBox(15,28,22,18,4);
      u8g.setColorIndex(1); u8g.drawRFrame(15,28,22,18,4);
      u8g.drawBox(21,32,3,10); u8g.drawBox(28,32,3,10);
    }
  }

  inline void metrics(const Scene &s) {
    // Small, always readable overrides. Only the right half is used.
    if (!PAGE_CONTAINS(41,49)) return;
    const uint8_t y=43;
    chevron(59,y,false); chevron(62,y,false);
    char buf[7];
    sprintf_P(buf,PSTR("%u%%"),s.rate);
    text(68,y,buf);
    icon(s.fan && s.blink ? FAN_A : FAN_B,94,y-1);
    sprintf_P(buf,PSTR("%u%%"),unsigned(s.fan));
    text(127-width(buf),y,buf);
  }

  inline void machine(const Scene &s) {
    if (PAGE_CONTAINS(0,49)) {
      u8g.drawBitmapP(0,0,7,50,plotter[s.frame]);
      if (s.mode!=IDLE) carriage(s);
    }
    if (s.mode==IDLE) {
      // Nameplate, availability, then media. Animation never masks an alert.
      if (PAGE_CONTAINS(0,39)) {
        text(60,2,F("ENDER 3"));
        u8g.drawHLine(106,5,20);
        u8g.drawRBox(59,13,66,15,5);
        u8g.setColorIndex(0);
        u8g.drawLine(65,20,68,23); u8g.drawLine(68,23,73,17);
        u8g.drawLine(65,19,68,22); u8g.drawLine(68,22,73,16);
        text(80,16+s.offset/5,F("READY"),true);
        u8g.setColorIndex(1);
        icon(SD,60,31);
        text(72,32,s.mounted?F("SD READY"):F("NO CARD"));
      }
    }
    else {
      if (PAGE_CONTAINS(0,39)) {
        icon(s.mode==HOLD ? PAUSE_ICON : PLAY,59,2);
        text(71,2,s.mode==HOLD ? F("PAUSED") : F("PLOTTING"));
        if (s.fromSD) {
          char value[6]; sprintf_P(value,PSTR("%u%%"),unsigned(s.pct));
          number(60,13,value);
          icon(SD,116,16);
          for(uint8_t x=59;x<126;x+=3) u8g.drawPixel(x,30);
          if (s.pct) u8g.drawBox(59,29,_MAX(1U,67U*s.pct/100U),3);
          icon(CLOCK_ICON,59,33); text(71,33,s.elapsed);
        }
        else {
          // Host jobs have a clock but no reliable file length.
          const uint8_t len=strlen(s.elapsed);
          if (len==5) {
            char part[3]={s.elapsed[0],s.elapsed[1],0};
            number(64,14,part);
            u8g.drawBox(86,17,3,3); u8g.drawBox(86,23,3,3);
            part[0]=s.elapsed[3]; part[1]=s.elapsed[4]; number(93,14,part);
          }
          else text(60,17,s.elapsed);
          text(60,32,len!=5?F("DAYS H:M"):s.elapsed[2]==':'?F("HR / MIN"):F("MIN / SEC"));
        }
      }
    }
    metrics(s);
  }
  inline void axes(const Scene &s) {
    const uint8_t start[]={1,39,77};
    for(uint8_t i=0;i<3;++i) {
      const uint8_t x=start[i];
      u8g.drawRBox(x,53,10,11,2);
      u8g.setColorIndex(0);
      char key[]={char('X'+i),0};
      center(x,55,10,key);
      u8g.setColorIndex(1);
      text(x+12,55,s.axis[i]);
    }
  }
}
