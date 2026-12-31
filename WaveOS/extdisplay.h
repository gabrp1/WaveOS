#pragma once
#include <M5Cardputer.h>

class ExtDisplay : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _light;
public:
  ExtDisplay() {
    auto bcfg = _bus.config();
    bcfg.spi_host = SPI2_HOST;
    bcfg.spi_mode = 0;
    bcfg.freq_write = 27000000;
    bcfg.freq_read = 16000000;
    bcfg.spi_3wire = false;
    bcfg.use_lock = true;
    bcfg.dma_channel = SPI_DMA_CH_AUTO;
    bcfg.pin_sclk = 40;
    bcfg.pin_mosi = 14;
    bcfg.pin_miso = 39;
    bcfg.pin_dc = 6;
    _bus.config(bcfg);
    _panel.setBus(&_bus);

    auto pcfg = _panel.config();
    pcfg.pin_cs = 5;
    pcfg.pin_rst = 3;
    pcfg.pin_busy = -1;
    pcfg.panel_width = 240;
    pcfg.panel_height = 320;
    pcfg.readable = false;
    pcfg.invert = false;
    pcfg.rgb_order = false;
    pcfg.bus_shared = true;
    _panel.config(pcfg);

    auto lcfg = _light.config();
    lcfg.pin_bl = 13;
    lcfg.invert = false;
    lcfg.freq = 44100;
    lcfg.pwm_channel = 7;
    _light.config(lcfg);
    _panel.setLight(&_light);
    setPanel(&_panel);
  }  lgfx::Panel_ILI9341 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _light;
};

static ExtDisplay extDisp;
static bool extReady = false;

static void extInit() {
  extDisp.init();
  extDisp.setRotation(1);
  extDisp.setBrightness(255);
  extDisp.fillScreen(TFT_BLACK);
  extReady = true;
}

static void extPush(M5Canvas &src) {
  if (!extReady) return;
  src.pushRotateZoom(&extDisp, 160, 120, 0, 1.333f, 1.777f);
}
