#pragma once
#include <M5GFX.h>
#include <lgfx/v1/panel/Panel_ILI9342.hpp>

class ExtDisplay : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9342 panelInst;
  lgfx::Bus_SPI busInst;
  lgfx::Light_PWM lightInst;
public:
  ExtDisplay() {
    auto bcfg = busInst.config();
    bcfg.spi_host = SPI3_HOST;
    bcfg.spi_mode = 0;
    bcfg.freq_write = 20000000;
    bcfg.freq_read = 16000000;
    bcfg.spi_3wire = true;
    bcfg.use_lock = true;
    bcfg.dma_channel = SPI_DMA_CH_AUTO;
    bcfg.pin_sclk = 40;
    bcfg.pin_mosi = 14;
    bcfg.pin_miso = -1;
    bcfg.pin_dc = 6;
    busInst.config(bcfg);
    panelInst.setBus(&busInst);

    auto pcfg = panelInst.config();
    pcfg.pin_cs = 5;
    pcfg.pin_rst = 3;
    pcfg.pin_busy = -1;
    pcfg.panel_width = 320;
    pcfg.panel_height = 240;
    pcfg.offset_x = 0;
    pcfg.offset_y = 0;
    pcfg.readable = false;
    pcfg.invert = false;
    pcfg.rgb_order = false; 
    pcfg.dlen_16bit = false;
    pcfg.bus_shared = false; 
    panelInst.config(pcfg);

    auto lcfg = lightInst.config();
    lcfg.pin_bl = 13;
    lcfg.invert = false;
    lcfg.freq = 44100;
    lcfg.pwm_channel = 7;
    lightInst.config(lcfg);
    panelInst.setLight(&lightInst);

    setPanel(&panelInst);
  }
};

inline ExtDisplay extDisp;

inline void extInit() {
  extDisp.init();
  extDisp.setRotation(3);
  extDisp.setBrightness(255);
  extDisp.fillScreen(TFT_BLACK);
}

inline void extPush(lgfx::LGFX_Sprite &sprite) {
  static bool ready = false;
  if (!ready) { extInit(); ready = true; }
  sprite.pushRotateZoom(&extDisp, 160, 120, 0, 1.333f, 1.333f);
}
