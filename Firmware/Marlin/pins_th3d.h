#pragma once
/**
 * TH3D Unified 2 Firmware - Consolidated Hardware Pin Overrides
 *
 * Included once from Marlin/src/pins/pins.h right after pins_lcd.h and
 * right before pins_postprocess.h. Keeping all TH3D pin workarounds here
 * leaves upstream Marlin pins_*.h files 100% untouched across upgrades.
 */

// ---------------------------------------------------------------------------
// TH3D EZBoard Lite (LPC1769)
// ---------------------------------------------------------------------------
#if MB(TH3D_EZBOARD)
  #undef BOARD_WEBSITE_URL
  #define BOARD_WEBSITE_URL "TH3DStudio.com"
#endif

// ---------------------------------------------------------------------------
// TH3D EZBoard V2 (STM32F405RG)
// ---------------------------------------------------------------------------
#if MB(TH3D_EZBOARD_V2)
  #undef BOARD_WEBSITE_URL
  #define BOARD_WEBSITE_URL "TH3DStudio.com"

  #if ANY(V3_EZABL_ON_SERVO, EZBOARD_PT100, ZSENSE8)
    #undef SERVO0_PIN
    #define SERVO0_PIN -1
  #endif

  #if ANY(V3_EZABL_ON_SERVO, ZSENSE8)
    #undef Z_STOP_PIN
    #define Z_STOP_PIN PA2
  #endif

  // Ender 6 swaps X/Y stepper drivers (and TMC UART addresses) on EZBoard V2.
  // Swapped here after pins_TH3D_EZBOARD_V2.h so Marlin 2.1.3's static_asserts pass.
  #if ENABLED(ENDER6)
    #undef X_STEP_PIN
    #undef X_DIR_PIN
    #undef X_ENABLE_PIN
    #undef Y_STEP_PIN
    #undef Y_DIR_PIN
    #undef Y_ENABLE_PIN
    #define X_STEP_PIN   PB8
    #define X_DIR_PIN    PC13
    #define X_ENABLE_PIN PC12
    #define Y_STEP_PIN   PB3
    #define Y_DIR_PIN    PD2
    #define Y_ENABLE_PIN PB5
    #ifdef X_SLAVE_ADDRESS
      #undef X_SLAVE_ADDRESS
      #define X_SLAVE_ADDRESS 1
    #endif
    #ifdef Y_SLAVE_ADDRESS
      #undef Y_SLAVE_ADDRESS
      #define Y_SLAVE_ADDRESS 0
    #endif
  #endif

  // PT100 kit shares PA2 with the servo pin
  #if ENABLED(EZBOARD_PT100)
    #undef TEMP_0_PIN
    #define TEMP_0_PIN PA2
  #endif

  // Match TH3D encoder direction on 12864 displays
  #if ANY(CR10_STOCKDISPLAY, MKS_MINI_12864)
    #undef BTN_EN1
    #undef BTN_EN2
    #define BTN_EN1 EXP1_05_PIN
    #define BTN_EN2 EXP1_03_PIN
  #endif
#endif

// ---------------------------------------------------------------------------
// BTT SKR Mini E3 V1.0 / V1.2 / V2.0 — Optional EZABL on PROBE header
// ---------------------------------------------------------------------------
#if MB(BTT_SKR_MINI_E3_V1_0, BTT_SKR_MINI_E3_V1_2, BTT_SKR_MINI_E3_V2_0)
  #if ENABLED(EZABL_ON_ZPROBE)
    #undef Z_STOP_PIN
    #undef Z_MIN_PROBE_PIN
    #define Z_STOP_PIN      PC14
    #define Z_MIN_PROBE_PIN PC2
  #endif
#endif

// ---------------------------------------------------------------------------
// BTT SKR Mini E3 V3.0 (G0B1) & V3.0.1 (F401)
// Prevent FAN1/FAN2 collisions when CONTROLLER_FAN_PIN / E0_AUTO_FAN_PIN are set
// (Restores the V3.0.1 fix that was dropped in the upstream 2.1.2.4 merge.)
// ---------------------------------------------------------------------------
#if MB(BTT_SKR_MINI_E3_V3_0, BTT_SKR_MINI_E3_V3_0_1)
  #if PIN_EXISTS(CONTROLLER_FAN)
    #undef FAN1_PIN
  #endif
  #if PIN_EXISTS(E0_AUTO_FAN)
    #undef FAN2_PIN
  #endif
#endif

// ---------------------------------------------------------------------------
// Creality V4.x / V4.2.x / V24S1 / Sovol V1.3.1 / V4.2.7 Clone
// ---------------------------------------------------------------------------
#if MB(CREALITY_V4, CREALITY_V422, CREALITY_V423, CREALITY_V425, CREALITY_V427, CREALITY_V431, CREALITY_V24S1, CREALITY_V24S1_301, SOVOL_V131, CREALITY_V427_CLONE)
  // EZOut filament sensor wiring (LCD header PC6 vs J1 port PA4)
  #if ENABLED(EZOUT_ENABLE) && DISABLED(EZOUT_ENABLE_J1)
    #undef FIL_RUNOUT_PIN
    #define FIL_RUNOUT_PIN PC6
    #undef BEEPER_PIN
    #define BEEPER_PIN -1
  #elif ENABLED(EZOUT_ENABLE_J1)
    #undef FIL_RUNOUT_PIN
    #define FIL_RUNOUT_PIN PA4
  #endif

  // Ender 3 S1 / Ender 7 12864 conversion uses PA2 on EXP3 pin 3
  #if ANY(ENDER3_S1_12864_LCD, ENDER7)
    #undef EXP3_03_PIN
    #define EXP3_03_PIN PA2
    #if ANY(CR10_STOCKDISPLAY, RET6_12864_LCD)
      #undef BTN_EN1
      #define BTN_EN1 PA2
    #endif
  #endif

  // TH3D MKS_MINI_12864 (Ender-2) wiring on EXP3 — also fixes V4.2.7 V2 Clone ENDER2
  #if ENABLED(MKS_MINI_12864)
    #ifndef EXP3_01_PIN
      #define EXP3_01_PIN PC6
      #define EXP3_02_PIN PB2
      #define EXP3_03_PIN PB10
      #define EXP3_04_PIN PB11
      #define EXP3_05_PIN PB14
      #define EXP3_06_PIN PB13
      #define EXP3_07_PIN PB12
      #define EXP3_08_PIN PB15
    #endif
    #undef DOGLCD_CS
    #undef DOGLCD_A0
    #undef DOGLCD_SCK
    #undef DOGLCD_MOSI
    #undef BTN_EN1
    #undef BTN_EN2
    #undef BTN_ENC
    #undef LCD_BACKLIGHT_PIN
    #define DOGLCD_CS         EXP3_07_PIN
    #define DOGLCD_A0         EXP3_06_PIN
    #define DOGLCD_SCK        EXP3_01_PIN
    #define DOGLCD_MOSI       EXP3_08_PIN
    #define BTN_EN1           EXP3_05_PIN
    #define BTN_EN2           EXP3_03_PIN
    #define BTN_ENC           EXP3_02_PIN
    #define LCD_BACKLIGHT_PIN -1
    #ifndef LCD_CONTRAST_INIT
      #define LCD_CONTRAST_INIT 160
    #endif
    #ifndef LCD_CONTRAST_MIN
      #define LCD_CONTRAST_MIN  120
    #endif
    #ifndef LCD_CONTRAST_MAX
      #define LCD_CONTRAST_MAX  180
    #endif
    #ifndef FORCE_SOFT_SPI
      #define FORCE_SOFT_SPI
    #endif
  #endif
#endif

// ---------------------------------------------------------------------------
// Creality E3 Free-Runs (STM32F401RET6) — TH3D compatibility overrides
// ---------------------------------------------------------------------------
#if MB(CREALITY_CR4NTXXC10)
  // Ensure part-cooling soft PWM matches legacy TH3D behavior
  #ifndef FAN_SOFT_PWM_REQUIRED
    #define FAN_SOFT_PWM_REQUIRED
  #endif
#endif

// ---------------------------------------------------------------------------
// Creality CR4NS200141C13 / Ender 5 S1 (STM32F401RE)
// ---------------------------------------------------------------------------
#if MB(CREALITY_F401RE)
  #ifndef FAN_SOFT_PWM_REQUIRED
    #define FAN_SOFT_PWM_REQUIRED
  #endif
#endif

// ---------------------------------------------------------------------------
// RAMPS / Creality Melzi-replacement / Anycubic Chiron / CR-20
// ---------------------------------------------------------------------------
#if MB(RAMPS_CREALITY, RAMPS_14_EFB, TRIGORILLA_14, TRIGORILLA_14_11)
  #if ENABLED(CHIRON)
    #undef HEATER_BED_PIN
    #define HEATER_BED_PIN MOSFET_B_PIN
  #endif
#endif

#if MB(RAMPS_CREALITY)
  // Ender 5 Plus uses physical XY MIN headers for XY MAX homing
  #if ENABLED(ENDER5_PLUS)
    #undef X_MIN_PIN
    #undef X_MAX_PIN
    #undef Y_MIN_PIN
    #undef Y_MAX_PIN
    #define X_MIN_PIN -1
    #define X_MAX_PIN 3
    #define Y_MIN_PIN -1
    #define Y_MAX_PIN 14
  #endif

  // CR-20 uses Creality MiniPanel 12864 pinout
  #if ENABLED(CR20)
    #undef BEEPER_PIN
    #undef LCD_BACKLIGHT_PIN
    #undef DOGLCD_A0
    #undef DOGLCD_CS
    #undef BTN_EN1
    #undef BTN_EN2
    #undef BTN_ENC
    #undef SD_DETECT_PIN
    #undef KILL_PIN
    #define BEEPER_PIN        37
    #define LCD_BACKLIGHT_PIN -1
    #define DOGLCD_A0         27
    #define DOGLCD_CS         25
    #define BTN_EN1           31
    #define BTN_EN2           33
    #define BTN_ENC           35
    #define SD_DETECT_PIN     -1
    #define KILL_PIN          64
  #endif
#endif

// ---------------------------------------------------------------------------
// MKS Robin Mini (Kingroon KP3)
// ---------------------------------------------------------------------------
#if MB(MKS_ROBIN_MINI)
  // Avoid conflict with TIMER_SERVO on STM32 HAL
  #undef TEMP_TIMER
  #define TEMP_TIMER 5
  #if ENABLED(KINGROON_KP3)
    #undef LCD_RESET_PIN
  #endif
#endif

// ---------------------------------------------------------------------------
// MKS Robin Nano V1/V2 (Kingroon KP3S / Zyltech Gear)
// ---------------------------------------------------------------------------
#if MB(MKS_ROBIN_NANO, MKS_ROBIN_NANO_V2)
  #if ANY(KINGROON_KP3S, KINGROON_KP3S_PRO, ZYLTECH_GEAR_V1, ZYLTECH_GEAR_V2_V3)
    #undef FAN1_PIN
    #define FAN1_PIN -1
  #endif
  #if ANY(ZYLTECH_GEAR_V1, ZYLTECH_GEAR_V2_V3)
    #undef TFT_RESET_PIN
  #endif
#endif

// ---------------------------------------------------------------------------
// MKS Monster 8 V2 — Optional Dual-Z on Driver 5 (E2 slot)
// (CR10_STOCKDISPLAY pinout is now native in upstream Marlin 2.1.3.)
// ---------------------------------------------------------------------------
#if MB(MKS_MONSTER8_V2)
  #if ENABLED(MKS_MONSTER_8_V2_DUALZ_MOTORS)
    #undef E2_ENABLE_PIN
    #undef E2_STEP_PIN
    #undef E2_DIR_PIN
    #undef E2_CS_PIN
    #undef E2_SERIAL_TX_PIN
    #undef E2_SERIAL_RX_PIN
    #define Z2_ENABLE_PIN    PD3
    #define Z2_STEP_PIN      PD2
    #define Z2_DIR_PIN       PD1
    #define Z2_CS_PIN        PD0
    #define Z2_SERIAL_TX_PIN PD0
    #define Z2_SERIAL_RX_PIN Z2_SERIAL_TX_PIN
  #endif
#endif

// ---------------------------------------------------------------------------
// Marlin 2.1.3 enforces FAN_SOFT_PWM when a board sets FAN_SOFT_PWM_REQUIRED
// (Creality V4 / V24S1 / F401 / Sovol / Voxelab). Enable it automatically here.
// ---------------------------------------------------------------------------
#if ENABLED(FAN_SOFT_PWM_REQUIRED) && DISABLED(FAN_SOFT_PWM)
  #define FAN_SOFT_PWM
#endif
