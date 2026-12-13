#include <Arduino.h>
#include "soc/periph_defs.h"
#include "soc/dport_reg.h"
#include "soc/rtc_cntl_reg.h"
#include "esp_private/periph_ctrl.h"
#include "esp_private/phy.h"

extern "C" {
void esp_phy_rftest_config(int);
void esp_phy_rftest_init(void);
void esp_phy_tx_contin_en(bool);
void set_chan_freq_sw_start(int8_t chan, int8_t sec, int8_t x);
void ram_start_tx_tone(uint8_t a, int b, uint8_t c, uint8_t d, int e, uint8_t f);
void esp_phy_wifi_tx_tone(int start, int chan, int backoff);
}

void setup() {
    Serial.begin(115200);
    delay(500);
    CLEAR_PERI_REG_MASK(RTC_CNTL_DIG_PWC_REG, RTC_CNTL_WIFI_FORCE_PD);
    periph_module_enable(PERIPH_WIFI_MODULE);
    // periph_module_enable(PERIPH_WIFI_BT_COMMON_MODULE);
    DPORT_REG_WRITE(DPORT_WIFI_CLK_EN_REG, 0xFFFFFFFF);
    esp_phy_rftest_config(1);
    esp_phy_enable(PHY_MODEM_WIFI);
    esp_phy_wifi_tx_tone(1, 6, 0);
    ram_start_tx_tone(1, 0, 0, 0, 0, 0);
    int i = 0;
    // wifi channels in mhz-2400 2, 7, 12, 17, 22, 27, 32, 37, 42, 47, 52, 
    int ch[] = {57, 62, 67, 72};
    while (1) {
        // if (Serial.available()) {
        //     String s = Serial.readStringUntil('\n');
        //     s.trim();
        //     if (s.length()) {
        //         long v = s.toInt();
        //         if (v >= 0 && v <= 84) set_chan_freq_sw_start((uint8_t)v, 0, 0);
        //     }
        // }
        set_chan_freq_sw_start(ch[i = (i + 1) % (sizeof(ch) / sizeof(ch[0]))], 0, 0);
        delayMicroseconds(500);
    }
}

void loop() {
  delay(1000);
}