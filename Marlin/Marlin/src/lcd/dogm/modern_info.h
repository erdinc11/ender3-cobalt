/** Product, firmware and board sheets. GPL-3.0-or-later */
#pragma once
void menu_info_board();
void menu_info_printer();

namespace Modern {
  static void chip(uint8_t x, uint8_t y) {
    // Six pin pairs and a registration dot.
    for (uint8_t i=0;i<6;++i) {
      const uint8_t u=6+4*i;
      u8g.drawBox(x+u,y,2,32);
      u8g.drawBox(x,y+u,32,2);
    }
    u8g.drawRBox(x+3,y+3,26,26,3);
    u8g.setColorIndex(0);
    u8g.drawBox(x+6,y+6,20,20);
    u8g.setColorIndex(1);
    u8g.drawBox(x+8,y+8,2,2);
    u8g.drawBox(x+12,y+12,8,8);
  }
  static void pen(uint8_t x,uint8_t y) {
    // Hollow pen carriage, nib and two isometric sheets.
    for (uint8_t i=0;i<2;++i) {
      const uint8_t v=y+30+i*4;
      u8g.drawLine(x,v,x+21,v+8); u8g.drawLine(x+21,v+8,x+42,v);
      if (!i) {
        u8g.drawLine(x,v,x+15,v-6); u8g.drawLine(x+27,v-6,x+42,v);
        u8g.drawLine(x+9,v,x+19,v+4); u8g.drawLine(x+19,v+4,x+26,v+1);
      }
    }
    u8g.drawBox(x+17,y,9,3);
    u8g.drawBox(x+17,y+4,9,16);
    u8g.setColorIndex(0);
    u8g.drawVLine(x+23,y+4,16);
    u8g.setColorIndex(1);
    for(uint8_t i=0;i<5;++i) u8g.drawHLine(x+17+i,y+21+i,9-2*i);
    u8g.drawVLine(x+21,y+26,4);
  }
  static void sheet(bool board) {
    const uint8_t slide=enter();
    u8g.setColorIndex(1);
    if (board) {
      chip(4+slide,5);
      text(50,3,F("MELZI"),true);
      text(50,16,F("CREALITY"));
      text(50,28,F("ATMEGA1284P"));
      u8g.drawHLine(2,41,124);
      text(2,45,F("BAUD " STRINGIFY(BAUDRATE)));
      text(73,45,F("PROTO " PROTOCOL_VERSION));
      text(2,56,F("PSU " PSU_NAME));
      text(73,56,F("16 MHZ"));
      return;
    }
    // Preserve the two scroll stops of Marlin's six-line Printer Info.
    if (!menuIndex) {
      pen(2+slide,3);
      text(53,4,F(MACHINE_NAME),true);
      text(53,17,F("PEN PLOTTER"));
      text(53,29,F(STRINGIFY(X_BED_SIZE) "X" STRINGIFY(Y_BED_SIZE) " MM"));
      text(53,40,F("EXTRUDERS " STRINGIFY(EXTRUDERS)));
    }
    else {
      u8g.drawRBox(2,2,124,15,5);
      u8g.setColorIndex(0);
      center(2,5,124,F("MARLIN"),true);
      u8g.setColorIndex(1);
      center(0,21,128,F(SHORT_BUILD_VERSION),true);
      center(0,33,128,F(STRING_DISTRIBUTION_DATE));
      center(0,43,128,F(WEBSITE_URL));
    }
    u8g.drawHLine(2,52,124);
    if (menuIndex) chevron(2,56,true);
    text(12,56,menuIndex?F("MACHINE"):F("FIRMWARE"));
    if (!menuIndex) chevron(69,56,false);
    u8g.drawBox(102,58,menuIndex?4:13,3);
    u8g.drawBox(menuIndex?110:119,58,menuIndex?13:4,3);
  }
}
