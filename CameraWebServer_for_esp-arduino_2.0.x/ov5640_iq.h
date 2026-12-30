// OV5640 Unified Image Quality (IQ), Heat Optimization & Adaptive High-FPS for XIAO ESP32-S3 Sense
// Auto-generated from table_5mp15_1130.h (FAE-1130) via tools/analyze_iq_table.py
//
// Features:
//   - Safe PID guard (s->id.PID == OV5640_PID): skips OV2640 / OV3660 with zero writes
//   - No software reset (0x3008=0x82): preserves AF firmware, Web UI controls, and user settings
//   - Compatible with Arduino-ESP32 2.0.x / 3.x / 4.x, ESP-IDF (C/C++), PlatformIO, SSCMA, ESPHome
//   - 1x IO drive heat optimization (0x302C bit[7:6] = 00)
//   - Adaptive SCLK & LENC in JPEG mode (zero center-redness / green-corners across all sizes):
//       * Full-array landscape (1280x1024 ~ 2560x1920): 70 MHz + LENC ON  -> 12.5-16.5 fps
//       * Binning sizes (96x96 ~ 1280x720, VTS=744):    40 MHz + LENC ON  -> 15.4-28.4 fps
//       * Portrait 9:16 (720x1280 / 864x1536 / 1088x1920): 40 MHz + LENC OFF -> 10.8 fps
//     RGB565 / non-JPEG modes automatically keep safe driver clocks
//
// Usage:
//   1) Call ov5640_apply_iq(s) ONCE after esp_camera_init(&config) (and initial set_framesize)
//   2) Call ov5640_apply_high_fps(s) after each runtime s->set_framesize(...) (e.g. in app_httpd.cpp)
//
// Compile-time switches (default 1; set to 0 to disable):
//   OV5640_ENABLE_IQ        - 122 FAE IQ registers + adaptive LENC + 0x460B=0x35
//   OV5640_ENABLE_HIGH_FPS  - Adaptive 70/40 MHz SCLK + 720p VTS=744 + 50/60Hz banding
//   OV5640_ENABLE_HEAT_OPT  - 0x302C 1x IO drive heat reduction
// Single-file sketches: define a switch to 0 before #include "ov5640_iq.h".
// Multi-file sketches (CameraWebServer .ino + app_httpd.cpp, ESP32-CAM_MJPEG2SD
// mjpeg2sd.cpp + appSpecific.cpp): each .cpp is a separate translation unit, so
// edit the defaults in this header or pass -DOV5640_ENABLE_...=0 to the whole
// build (e.g. PlatformIO build_flags); defining it only in the .ino does not
// affect the .cpp files.
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_camera.h"
#if defined(CONFIG_IDF_TARGET_ESP32S3)
#include "soc/lcd_cam_struct.h"
#endif

#ifndef OV5640_ENABLE_IQ
#define OV5640_ENABLE_IQ 1
#endif

#ifndef OV5640_ENABLE_HEAT_OPT
#define OV5640_ENABLE_HEAT_OPT 1
#endif

#ifndef OV5640_ENABLE_HIGH_FPS
#define OV5640_ENABLE_HIGH_FPS 1
#endif

#ifndef OV5640_FULL_ARRAY_SCLK_MHZ
#define OV5640_FULL_ARRAY_SCLK_MHZ 70.0
#endif

#ifndef OV5640_BINNING_SCLK_MHZ
#define OV5640_BINNING_SCLK_MHZ 40.0
#endif

#ifndef OV5640_PORTRAIT_SCLK_MHZ
#define OV5640_PORTRAIT_SCLK_MHZ 40.0
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if OV5640_ENABLE_IQ
static const uint16_t kOv5640IqRegs[][2] = {  // 122 registers
  // IQ: AWB (0x5180-0x51D0)
  {0x5180, 0xFF},
  {0x5181, 0xF2},
  {0x5182, 0x00},
  {0x5183, 0x14},
  {0x5184, 0x25},
  {0x5185, 0x24},
  {0x5186, 0x10},
  {0x5187, 0x10},
  {0x5188, 0x10},
  {0x5189, 0x6D},
  {0x518A, 0x53},
  {0x518B, 0x90},
  {0x518C, 0x8C},
  {0x518D, 0x3B},
  {0x518E, 0x2C},
  {0x518F, 0x59},
  {0x5190, 0x42},
  {0x5191, 0xF8},
  {0x5192, 0x04},
  {0x5193, 0x70},
  {0x5194, 0xF0},
  {0x5195, 0xF0},
  {0x5196, 0x03},
  {0x5197, 0x01},
  {0x5198, 0x04},
  {0x5199, 0x00},
  {0x519A, 0x04},
  {0x519B, 0x13},
  {0x519C, 0x06},
  {0x519D, 0x9E},
  {0x519E, 0x38},
  // IQ: CIP / DENOISE / SHARPNESS (0x5300-0x530F)
  {0x5300, 0x08},
  {0x5301, 0x30},
  {0x5302, 0x10},
  {0x5303, 0x00},
  {0x5304, 0x08},
  {0x5305, 0x30},
  {0x5306, 0x08},
  {0x5307, 0x16},
  {0x5309, 0x08},
  {0x530A, 0x30},
  {0x530B, 0x04},
  {0x530C, 0x06},
  // IQ: GAMMA (0x5480-0x5490)
  {0x5480, 0x01},
  {0x5481, 0x08},
  {0x5482, 0x14},
  {0x5483, 0x28},
  {0x5484, 0x51},
  {0x5485, 0x65},
  {0x5486, 0x71},
  {0x5487, 0x7D},
  {0x5488, 0x87},
  {0x5489, 0x91},
  {0x548A, 0x9A},
  {0x548B, 0xAA},
  {0x548C, 0xB8},
  {0x548D, 0xCD},
  {0x548E, 0xDD},
  {0x548F, 0xEA},
  {0x5490, 0x1D},
  // IQ: LENC (0x5800-0x583D, window-dependent!)
  {0x5800, 0x2A},
  {0x5801, 0x1A},
  {0x5802, 0x13},
  {0x5803, 0x13},
  {0x5804, 0x1B},
  {0x5805, 0x2B},
  {0x5806, 0x10},
  {0x5807, 0x09},
  {0x5808, 0x07},
  {0x5809, 0x07},
  {0x580A, 0x0A},
  {0x580B, 0x10},
  {0x580C, 0x08},
  {0x580D, 0x03},
  {0x580E, 0x00},
  {0x580F, 0x00},
  {0x5810, 0x04},
  {0x5811, 0x09},
  {0x5812, 0x09},
  {0x5813, 0x03},
  {0x5814, 0x00},
  {0x5815, 0x00},
  {0x5816, 0x04},
  {0x5817, 0x09},
  {0x5818, 0x0D},
  {0x5819, 0x06},
  {0x581A, 0x03},
  {0x581B, 0x04},
  {0x581C, 0x06},
  {0x581D, 0x0D},
  {0x581E, 0x21},
  {0x581F, 0x11},
  {0x5820, 0x0A},
  {0x5821, 0x0A},
  {0x5822, 0x13},
  {0x5823, 0x23},
  {0x5824, 0x13},
  {0x5825, 0x24},
  {0x5826, 0x24},
  {0x5827, 0x22},
  {0x5828, 0x04},
  {0x5829, 0x10},
  {0x582A, 0x22},
  {0x582B, 0x22},
  {0x582C, 0x22},
  {0x582D, 0x22},
  {0x582E, 0x10},
  {0x582F, 0x22},
  {0x5830, 0x42},
  {0x5831, 0x22},
  {0x5832, 0x22},
  {0x5833, 0x10},
  {0x5834, 0x22},
  {0x5835, 0x22},
  {0x5836, 0x22},
  {0x5837, 0x00},
  {0x5838, 0x12},
  {0x5839, 0x12},
  {0x583A, 0x10},
  {0x583B, 0x10},
  {0x583C, 0x02},
  {0x583D, 0xCE},
};
#endif

static inline void ov5640_delay_ms(uint32_t ms) {
  vTaskDelay(pdMS_TO_TICKS(ms));
}

static inline int ov5640_rd8(sensor_t *s, uint16_t reg) {
  return (s && s->get_reg) ? s->get_reg(s, reg, 0xFF) : -1;
}

static inline int ov5640_rd16(sensor_t *s, uint16_t reg) {
  int hi = ov5640_rd8(s, reg);
  int lo = ov5640_rd8(s, reg + 1);
  return (hi < 0 || lo < 0) ? -1 : ((hi << 8) | lo);
}

static inline int ov5640_wr16(sensor_t *s, uint16_t reg, uint16_t val) {
  int ret = s->set_reg(s, reg, 0xFF, (val >> 8) & 0xFF);
  return ret ? ret : s->set_reg(s, reg + 1, 0xFF, val & 0xFF);
}

static inline double ov5640_actual_xclk_mhz(const sensor_t *s) {
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  unsigned source = LCD_CAM.cam_ctrl.cam_clk_sel;
  unsigned integral = LCD_CAM.cam_ctrl.cam_clkm_div_num;
  unsigned num = LCD_CAM.cam_ctrl.cam_clkm_div_b;
  unsigned den = LCD_CAM.cam_ctrl.cam_clkm_div_a;
  if (source == 3 && integral > 0) {
    return 160.0 / ((double)integral + (den ? ((double)num / (double)den) : 0.0));
  }
#endif
  return (s && s->xclk_freq_hz > 0) ? ((double)s->xclk_freq_hz / 1e6) : 20.0;
}

static inline double ov5640_pre_div(unsigned code) {
  switch (code) {
    case 2: return 2.0;
    case 3: return 3.0;
    case 4: return 4.0;
    case 5: return 1.5;
    case 6: return 6.0;
    case 7: return 2.5;
    case 8: return 8.0;
    default: return 1.0;
  }
}

static inline double ov5640_actual_sclk_mhz(sensor_t *s) {
  if (!s || s->id.PID != OV5640_PID || !s->get_reg) {
    return 0.0;
  }
  int r3034 = ov5640_rd8(s, 0x3034);
  int r3035 = ov5640_rd8(s, 0x3035);
  int r3036 = ov5640_rd8(s, 0x3036);
  int r3037 = ov5640_rd8(s, 0x3037);
  int r3108 = ov5640_rd8(s, 0x3108);
  if (r3034 < 0 || r3035 < 0 || r3036 < 0 || r3037 < 0 || r3108 < 0) {
    return 0.0;
  }
  double xclk = ov5640_actual_xclk_mhz(s);
  double refin = xclk / ov5640_pre_div((unsigned)(r3037 & 0x0F));
  double vco = refin * (double)r3036;
  double sys = (double)((r3035 >> 4) ? (r3035 >> 4) : 16);
  double root2x = (r3037 & 0x10) ? 2.0 : 1.0;
  unsigned bcode = (unsigned)(r3034 & 0x0F);
  double bdiv = (bcode == 8) ? 2.0 : (bcode == 10 ? 2.5 : 1.0);
  double base = vco / sys / root2x / bdiv;
  return base / (double)(1U << (r3108 & 0x03));
}

static inline bool ov5640_update_banding(sensor_t *s) {
  if (!s || s->id.PID != OV5640_PID || !s->set_reg || !s->get_reg) {
    return false;
  }
  double sclk = ov5640_actual_sclk_mhz(s);
  int hts = ov5640_rd16(s, 0x380C);
  int vts = ov5640_rd16(s, 0x380E);
  if (hts <= 0 || vts <= 4 || sclk <= 0.0) {
    return false;
  }
  unsigned band50 = (unsigned)(sclk * 1e6 / (double)hts / 100.0);
  unsigned band60 = (unsigned)(sclk * 1e6 / (double)hts / 120.0);
  if (!band50 || !band60 || band50 > 1023 || band60 > 1023) {
    return false;
  }
  unsigned max50 = (unsigned)(vts - 4) / band50;
  unsigned max60 = (unsigned)(vts - 4) / band60;
  if (max50 < 1) max50 = 1;
  if (max60 < 1) max60 = 1;
  if (max50 > 255) max50 = 255;
  if (max60 > 255) max60 = 255;
  int ret = s->set_reg(s, 0x3008, 0xFF, 0x42);
  ret |= ov5640_wr16(s, 0x3A08, (uint16_t)band50);
  ret |= ov5640_wr16(s, 0x3A0A, (uint16_t)band60);
  ret |= ov5640_wr16(s, 0x3A02, (uint16_t)vts);
  ret |= ov5640_wr16(s, 0x3A14, (uint16_t)vts);
  ret |= s->set_reg(s, 0x3A0E, 0xFF, (uint8_t)max50);
  ret |= s->set_reg(s, 0x3A0D, 0xFF, (uint8_t)max60);
  ret |= s->set_reg(s, 0x3008, 0xFF, 0x02);
  ov5640_delay_ms(50);
  return ret == 0;
}

static inline bool ov5640_apply_sclk_mhz(sensor_t *s, double target_mhz) {
  if (!s || s->id.PID != OV5640_PID || !s->set_reg || target_mhz < 10.0 || target_mhz > 84.0) {
    return false;
  }
  double xclk = ov5640_actual_xclk_mhz(s);
  if (xclk < 6.0 || xclk > 32.0) {
    return false;
  }
  // SCLK = XCLK * mult / (30.0 * sys), VCO = target_mhz * 10.0 * sys (keep VCO in 500-1000 MHz)
  unsigned sys = (target_mhz < 50.0) ? 2U : 1U;
  unsigned mult = (unsigned)(target_mhz * 30.0 * (double)sys / xclk + 0.5);
  if (mult > 127) mult &= ~1U;
  if (sys == 2U && mult > 252) {
    sys = 1U;
    mult = (unsigned)(target_mhz * 30.0 / xclk + 0.5);
    if (mult > 127) mult &= ~1U;
  }
  if (mult < 4 || mult > 252) {
    return false;
  }
  int ret = s->set_reg(s, 0x3008, 0xFF, 0x42);
  ov5640_delay_ms(30);
  ret |= s->set_reg(s, 0x3039, 0xFF, 0x00);
  ret |= s->set_reg(s, 0x3034, 0xFF, 0x1A);
  ret |= s->set_reg(s, 0x3035, 0xFF, (uint8_t)((sys << 4) | 0x01));
  ret |= s->set_reg(s, 0x3036, 0xFF, (uint8_t)mult);
  ret |= s->set_reg(s, 0x3037, 0xFF, 0x13);
  ret |= s->set_reg(s, 0x3108, 0xFF, 0x01);
  ret |= s->set_reg(s, 0x3824, 0xFF, 0x04);
  ret |= s->set_reg(s, 0x460C, 0xFF, 0x22);
  ret |= s->set_reg(s, 0x3103, 0xFF, 0x13);
  ret |= s->set_reg(s, 0x3008, 0xFF, 0x02);
  ov5640_delay_ms(80);
  return ret == 0;
}

static inline bool ov5640_apply_70mhz_pll(sensor_t *s) {
  return ov5640_apply_sclk_mhz(s, OV5640_FULL_ARRAY_SCLK_MHZ);
}

static inline bool ov5640_is_portrait_mode(sensor_t *s) {
  int out_w = ov5640_rd16(s, 0x3808);
  int out_h = ov5640_rd16(s, 0x380A);
  return (out_w > 0 && out_h > out_w);
}

static inline bool ov5640_is_binning_mode(sensor_t *s) {
  int r3821 = ov5640_rd8(s, 0x3821);
  return (s->status.binning != 0) || (r3821 >= 0 && (r3821 & 0x01) != 0);
}

// Call after every runtime s->set_framesize(...) (e.g., in app_httpd.cpp).
// Syncs LENC (OFF for 9:16 portrait crop, ON otherwise) and applies adaptive SCLK + banding:
//   - Full-array landscape (SXGA ~ 5MP): 70 MHz -> 12.5-16.5 fps (clean, zero redness)
//   - Binning sizes (96x96 ~ 720p, VTS=744): 40 MHz -> 15.4-28.4 fps (zero center redness)
//   - Portrait 9:16 (P_HD / P_3MP / P_FHD): 40 MHz + LENC OFF -> 10.8 fps (zero color cast)
static inline bool ov5640_apply_high_fps(sensor_t *s) {
  if (!s || s->id.PID != OV5640_PID || !s->set_reg) {
    return false;
  }
  int ret = 0;
#if OV5640_ENABLE_IQ || OV5640_ENABLE_HIGH_FPS
  bool is_portrait = ov5640_is_portrait_mode(s);
#endif
#if OV5640_ENABLE_IQ
  // Portrait 9:16 crops center 42% horizontally; disabling LENC avoids top/bottom green tint.
  ret |= s->set_lenc ? s->set_lenc(s, is_portrait ? 0 : 1)
                     : s->set_reg(s, 0x5000, 0x80, is_portrait ? 0x00 : 0x80);
#endif
#if OV5640_ENABLE_HIGH_FPS
  if (s->pixformat != PIXFORMAT_JPEG) {
    return ret == 0;
  }
  // Compact 720p window (HTS=1892, VTS=744 -> 28.4 fps @ 40 MHz, full 50Hz banding exposure)
  if (s->status.framesize == FRAMESIZE_HD && s->set_res_raw) {
    ret |= s->set_res_raw(s, 0, 250, 2623, 1705, 16, 4, 1892, 744, 1280, 720, false, true);
    ov5640_delay_ms(40);
  }
  ret |= s->set_reg(s, 0x460B, 0xFF, 0x35);
  bool is_binning = ov5640_is_binning_mode(s);
  int hts = ov5640_rd16(s, 0x380C);
  double target_mhz = OV5640_FULL_ARRAY_SCLK_MHZ;
  if (is_portrait) {
    target_mhz = OV5640_PORTRAIT_SCLK_MHZ;
  } else if (is_binning || (hts > 0 && hts < 2400)) {
    target_mhz = OV5640_BINNING_SCLK_MHZ;
  }
  if (!ov5640_apply_sclk_mhz(s, target_mhz)) return false;
  if (!ov5640_update_banding(s)) return false;
#endif
  return ret == 0;
}

// Call ONCE after esp_camera_init(&config) (and after initial set_framesize if any).
static inline bool ov5640_apply_iq(sensor_t *s) {
  if (!s || s->id.PID != OV5640_PID || !s->set_reg) {
    return false;
  }
  int ret = 0;
#if OV5640_ENABLE_HEAT_OPT
  // Lower IO drive capability (0x302C bit[7:6]: 11=4x -> 00=1x) to reduce heat
  ret |= s->set_reg(s, 0x302C, 0xC0, 0x00);
#endif
#if OV5640_ENABLE_IQ
  const size_t n = sizeof(kOv5640IqRegs) / sizeof(kOv5640IqRegs[0]);
  for (size_t i = 0; i < n; i++) {
    ret |= s->set_reg(s, kOv5640IqRegs[i][0], 0xFF, kOv5640IqRegs[i][1]);
  }
  // In JPEG mode, 0x460B=0x35 prevents halved frame rate on non-binned sizes (SXGA ~ 5MP)
  if (s->pixformat == PIXFORMAT_JPEG) {
    ret |= s->set_reg(s, 0x460B, 0xFF, 0x35);
  }
#endif
  // Sync adaptive LENC (always) and adaptive SCLK/banding (when OV5640_ENABLE_HIGH_FPS=1)
  if (!ov5640_apply_high_fps(s)) {
    ret |= 1;
  }
  return ret == 0;
}

#ifdef __cplusplus
}
#endif
