#pragma once
/**
 * TH3D Unified 2 Firmware - Consolidated Configuration_adv.h Overrides
 *
 * Included once at the bottom of stock Marlin 2.1.3 Configuration_adv.h.
 * Keeping every TH3D override here keeps upstream Configuration_adv.h
 * 99.99% stock so future Marlin upgrades are effortless.
 */

// ---------------------------------------------------------------------------
// Config Export
// ---------------------------------------------------------------------------
#undef CONFIG_EXPORT
#define CONFIG_EXPORT 2

// ---------------------------------------------------------------------------
// Custom Thermistor #1000 Parameters (Sovol SV06/Plus vs Generic)
// ---------------------------------------------------------------------------
#if TEMP_SENSOR_0 == 1000
  #undef HOTEND0_PULLUP_RESISTOR_OHMS
  #undef HOTEND0_RESISTANCE_25C_OHMS
  #undef HOTEND0_BETA
  #undef HOTEND0_SH_C_COEFF
  #if ANY(SOVOL_SV06, SOVOL_SV06_PLUS)
    #define HOTEND0_PULLUP_RESISTOR_OHMS    4700
    #define HOTEND0_RESISTANCE_25C_OHMS    94162
    #define HOTEND0_BETA                    4160
    #define HOTEND0_SH_C_COEFF                 0
  #else
    #define HOTEND0_PULLUP_RESISTOR_OHMS    4700
    #define HOTEND0_RESISTANCE_25C_OHMS   100000
    #define HOTEND0_BETA                    3950
    #define HOTEND0_SH_C_COEFF                 0
  #endif
#endif

// ---------------------------------------------------------------------------
// Thermal Protection & Bang-Bang Bed Check
// ---------------------------------------------------------------------------
#undef BED_CHECK_INTERVAL
#define BED_CHECK_INTERVAL 100

#if ENABLED(THERMAL_PROTECTION_HOTENDS)
  #undef THERMAL_PROTECTION_PERIOD
  #define THERMAL_PROTECTION_PERIOD 60
  #undef WATCH_TEMP_PERIOD
  #define WATCH_TEMP_PERIOD 60
#endif

#if ENABLED(THERMAL_PROTECTION_BED)
  #undef THERMAL_PROTECTION_BED_PERIOD
  #define THERMAL_PROTECTION_BED_PERIOD 100
  #undef WATCH_BED_TEMP_PERIOD
  #define WATCH_BED_TEMP_PERIOD 200
#endif

#undef AUTOTEMP

// ---------------------------------------------------------------------------
// Controller Fans (board-specific defaults)
// ---------------------------------------------------------------------------
#if ENABLED(CHIRON) && DISABLED(USE_CONTROLLER_FAN)
  #define USE_CONTROLLER_FAN
  #define CONTROLLER_FAN_PIN 7
  #define CONTROLLER_FAN_EDITABLE
#elif ENABLED(SKR_E3_MINI_V3_0) && DISABLED(USE_CONTROLLER_FAN)
  #define USE_CONTROLLER_FAN
  #if ENABLED(E3MINIV3_F4CPU)
    #define CONTROLLER_FAN_PIN PA8
  #else
    #define CONTROLLER_FAN_PIN PC7
  #endif
  #define CONTROLLER_FAN_EDITABLE
#elif (ENABLED(EZBOARD) || ENABLED(EZBOARD_V2)) && DISABLED(USE_CONTROLLER_FAN) && DISABLED(EZBOARD_FAN2_HOTEND_MODE)
  #define USE_CONTROLLER_FAN
  #if ENABLED(EZBOARD_V2)
    #define CONTROLLER_FAN_PIN PC7
  #else
    #define CONTROLLER_FAN_PIN P1_22
  #endif
  #define CONTROLLER_FAN_EDITABLE
#elif ENABLED(SKR_E3_MINI_V2_0) && DISABLED(USE_CONTROLLER_FAN)
  #define USE_CONTROLLER_FAN
  #define CONTROLLER_FAN_PIN PC7
  #define CONTROLLER_FAN_EDITABLE
#elif ENABLED(MKS_MONSTER_8_V2_FAN1) && DISABLED(USE_CONTROLLER_FAN)
  #define USE_CONTROLLER_FAN
  #define CONTROLLER_FAN_PIN PA1
  #define CONTROLLER_FAN_EDITABLE
#endif

#if ENABLED(USE_CONTROLLER_FAN)
  #ifndef CONTROLLERFAN_SPEED_MIN
    #define CONTROLLERFAN_SPEED_MIN 0
  #endif
  #ifndef CONTROLLERFAN_SPEED_ACTIVE
    #define CONTROLLERFAN_SPEED_ACTIVE 255
  #endif
  #ifndef CONTROLLERFAN_SPEED_IDLE
    #define CONTROLLERFAN_SPEED_IDLE 0
  #endif
  #ifndef CONTROLLERFAN_IDLE_TIME
    #define CONTROLLERFAN_IDLE_TIME 60
  #endif
  #ifndef CONTROLLER_FAN_BED_HEATING
    #define CONTROLLER_FAN_BED_HEATING
  #endif
  #if ENABLED(CONTROLLER_FAN_EDITABLE) && !defined(CONTROLLER_FAN_MENU)
    #define CONTROLLER_FAN_MENU
  #endif
#endif

// ---------------------------------------------------------------------------
// Hotend Auto-Fan Pins
// ---------------------------------------------------------------------------
#if ENABLED(MKS_MONSTER_8_V2_FAN2)
  #undef E0_AUTO_FAN_PIN
  #define E0_AUTO_FAN_PIN PA0
#elif ENABLED(CHIRON)
  #undef E0_AUTO_FAN_PIN
  #define E0_AUTO_FAN_PIN 44
#elif ENABLED(SKR_E3_MINI_V3_0)
  #undef E0_AUTO_FAN_PIN
  #if ENABLED(E3MINIV3_F4CPU)
    #define E0_AUTO_FAN_PIN PC8
  #else
    #define E0_AUTO_FAN_PIN PB15
  #endif
#elif ANY(ENDER3_S1, ENDER3_S1_PRO, ENDER3_S1_PLUS, ENDER5_S1)
  #undef E0_AUTO_FAN_PIN
  #define E0_AUTO_FAN_PIN PC0
#elif ENABLED(EZBOARD_FAN2_HOTEND_MODE)
  #undef E0_AUTO_FAN_PIN
  #if ENABLED(EZBOARD_V2)
    #define E0_AUTO_FAN_PIN PC7
  #else
    #define E0_AUTO_FAN_PIN P1_22
  #endif
#endif

#ifndef E1_AUTO_FAN_PIN
  #define E1_AUTO_FAN_PIN -1
#endif

// ---------------------------------------------------------------------------
// Homing & Probe Timing
// ---------------------------------------------------------------------------
#ifndef QUICK_HOME
  #define QUICK_HOME
#endif

#if ENABLED(BLTOUCH)
  #undef BLTOUCH_DELAY
  #define BLTOUCH_DELAY 250
  #if ENABLED(EZABL_SUPERFASTPROBE)
    #undef BLTOUCH_HS_MODE
    #define BLTOUCH_HS_MODE true
  #endif
#endif

#if ALL(CHIRON, ABL_ENABLE) || ALL(MKS_MONSTER_8_V2_DUALZ_MOTORS, ABL_ENABLE)
  #ifndef Z_STEPPER_AUTO_ALIGN
    #define Z_STEPPER_AUTO_ALIGN
    #define G34_MAX_GRADE              5
    #define Z_STEPPER_ALIGN_ITERATIONS 5
    #define Z_STEPPER_ALIGN_ACC        0.02
    #define RESTORE_LEVELING_AFTER_G34
  #endif
#endif

// ---------------------------------------------------------------------------
// Input Shaping (Fixes 2.98e SHAPING_ZETA_Y -> INPUT_SHAPING_DAMPING_Y typo!)
// ---------------------------------------------------------------------------
#if ENABLED(INPUT_SHAPING)
  #define INPUT_SHAPING_X
  #define INPUT_SHAPING_Y
  #ifndef INPUT_SHAPING_FREQ_X
    #define INPUT_SHAPING_FREQ_X 40.0
  #endif
  #ifndef INPUT_SHAPING_DAMPING_X
    #define INPUT_SHAPING_DAMPING_X 0.15
  #endif
  #ifndef INPUT_SHAPING_FREQ_Y
    #define INPUT_SHAPING_FREQ_Y 40.0
  #endif
  #ifndef INPUT_SHAPING_DAMPING_Y
    #define INPUT_SHAPING_DAMPING_Y 0.15
  #endif
  #define SHAPING_FREQ_X  INPUT_SHAPING_FREQ_X
  #define SHAPING_ZETA_X  INPUT_SHAPING_DAMPING_X
  #define SHAPING_FREQ_Y  INPUT_SHAPING_FREQ_Y
  #define SHAPING_ZETA_Y  INPUT_SHAPING_DAMPING_Y
  #define SHAPING_MENU
#endif

// Keep Z stepper energized by default
#undef DISABLE_IDLE_Z

// ---------------------------------------------------------------------------
// LCD, Encoder, LEDs & Progress Options
// ---------------------------------------------------------------------------
#undef ENCODER_10X_STEPS_PER_SEC
#undef ENCODER_100X_STEPS_PER_SEC
#define ENCODER_10X_STEPS_PER_SEC  80
#define ENCODER_100X_STEPS_PER_SEC 160

#ifndef BEEP_ON_FEEDRATE_CHANGE
  #define BEEP_ON_FEEDRATE_CHANGE
  #define FEEDRATE_CHANGE_BEEP_DURATION   10
  #define FEEDRATE_CHANGE_BEEP_FREQUENCY 5000
#endif

#if ENABLED(PROBE_OFFSET_WIZARD)
  #undef PROBE_OFFSET_WIZARD_START_Z
  #define PROBE_OFFSET_WIZARD_START_Z -4.0
#endif

#if HAS_MARLINUI_MENU
  #if DISABLED(SPACE_SAVER_2560)
    #define LCD_INFO_MENU
    #define TURBO_BACK_MENU_ITEM
    #define LCD_DECIMAL_SMALL_XY
  #endif
  #define SOUND_MENU_ITEM
  #undef LCD_TIMEOUT_TO_STATUS
  #define LCD_TIMEOUT_TO_STATUS 10000
  #undef BOOTSCREEN_TIMEOUT
  #define BOOTSCREEN_TIMEOUT 1000
  #if DISABLED(DWIN_CREALITY_LCD)
    #define STATUS_MESSAGE_SCROLLING
  #endif
  #if ENABLED(RGB_LIGHTS)
    #define LED_CONTROL_MENU
    #undef LED_USER_PRESET_RED
    #undef LED_USER_PRESET_GREEN
    #undef LED_USER_PRESET_BLUE
    #undef LED_USER_PRESET_WHITE
    #define LED_USER_PRESET_RED     130
    #define LED_USER_PRESET_GREEN   203
    #define LED_USER_PRESET_BLUE    225
    #define LED_USER_PRESET_WHITE     0
    #define LED_USER_PRESET_STARTUP
  #endif
#endif

#if DISABLED(DWIN_CREALITY_LCD)
  #ifndef SET_PROGRESS_MANUALLY
    #define SET_PROGRESS_MANUALLY
    #define SET_PROGRESS_PERCENT
    #define SET_REMAINING_TIME
  #endif
  #if HAS_DISPLAY && NONE(DWIN_MARLINUI_PORTRAIT, DWIN_MARLINUI_LANDSCAPE)
    #ifndef SHOW_PROGRESS_PERCENT
      #define SHOW_PROGRESS_PERCENT
    #endif
    #ifndef SHOW_ELAPSED_TIME
      #define SHOW_ELAPSED_TIME
    #endif
  #endif
#endif

// ---------------------------------------------------------------------------
// SD Card & Power Loss Recovery
// ---------------------------------------------------------------------------
#if ENABLED(KINGROON_KP3)
  #undef SD_DETECT_STATE
  #define SD_DETECT_STATE LOW
#endif

#if ENABLED(SPACE_SAVER_2560)
  #define SDCARD_READONLY
  #undef SD_MENU_CONFIRM_START
  #define NO_SD_AUTOSTART
#endif

#if ENABLED(POWER_LOSS_RECOVERY)
  #undef PLR_ENABLED_DEFAULT
  #define PLR_ENABLED_DEFAULT true
  #undef POWER_LOSS_PIN
  #define POWER_LOSS_PIN -1
#endif

#if ENABLED(BTT_TOUCH_SCREEN)
  #define LONG_FILENAME_HOST_SUPPORT
  #define LONG_FILENAME_WRITE_SUPPORT
  #define AUTO_REPORT_SD_STATUS
  #define EMERGENCY_PARSER
  #define SERIAL_FLOAT_PRECISION 4
  #define AUTO_REPORT_POSITION
  #define EXTENDED_CAPABILITIES_REPORT
  #define M115_GEOMETRY_REPORT
  #define M114_DETAIL
  #define REPORT_FAN_CHANGE
#else
  #undef EXTENDED_CAPABILITIES_REPORT
#endif

#if NONE(DWIN_CREALITY_LCD, SPACE_SAVER_2560)
  #define SCROLL_LONG_FILENAMES
#endif

#if DISABLED(SPACE_SAVER_2560)
  #define CONFIGURATION_EMBEDDING
#endif

#ifndef SDCARD_CONNECTION
  #define SDCARD_CONNECTION ONBOARD
#endif

// Status screen animations & optional games
#if HAS_MARLINUI_U8GLIB
  #if ANY(DWIN_MARLINUI_PORTRAIT, DWIN_MARLINUI_LANDSCAPE)
    #undef STATUS_BED_ANIM
  #endif
  #define STATUS_ALT_BED_BITMAP
  #define STATUS_ALT_FAN_BITMAP
  #undef STATUS_FAN_FRAMES
  #define STATUS_FAN_FRAMES 4
  #define STATUS_HEAT_PERCENT
  #if DISABLED(SPACE_SAVER_2560)
    #define BOOT_MARLIN_LOGO_ANIMATED
  #endif
  #if ENABLED(GAMES_MODE)
    #define MARLIN_BRICKOUT
    #define MARLIN_INVADERS
    #define MARLIN_SNAKE
  #endif
#endif

// ---------------------------------------------------------------------------
// Babystepping (2.1.3: INTEGRATED_BABYSTEPPING removed, BABYSTEP_GFX_OVERLAY renamed)
// ---------------------------------------------------------------------------
#ifndef BABYSTEPPING
  #define BABYSTEPPING
#endif
#define BABYSTEP_WITHOUT_HOMING
#define BABYSTEP_ALWAYS_AVAILABLE
#define BABYSTEP_MILLIMETER_UNITS
#undef BABYSTEP_MULTIPLICATOR_Z
#if ENABLED(FINE_BABYSTEPPING)
  #define BABYSTEP_MULTIPLICATOR_Z 0.010
#else
  #define BABYSTEP_MULTIPLICATOR_Z 0.025
#endif
#ifndef BABYSTEP_MULTIPLICATOR_XY
  #define BABYSTEP_MULTIPLICATOR_XY 1
#endif
#if DISABLED(DWIN_CREALITY_LCD)
  #define DOUBLECLICK_FOR_Z_BABYSTEPPING
  #undef DOUBLECLICK_MAX_INTERVAL
  #define DOUBLECLICK_MAX_INTERVAL 2000
#endif
#if ENABLED(ABL_ENABLE)
  #define BABYSTEP_ZPROBE_OFFSET
  #if NONE(DWIN_CREALITY_LCD, DWIN_CREALITY_LCD_ENHANCED, DWIN_CREALITY_LCD_JYERSUI, DWIN_MARLINUI_PORTRAIT, DWIN_MARLINUI_LANDSCAPE)
    #define BABYSTEP_GFX_OVERLAY
  #endif
#endif

// ---------------------------------------------------------------------------
// Linear Advance
// ---------------------------------------------------------------------------
#if ENABLED(LINEAR_ADVANCE)
  #define LIN_ADVANCE
  #undef ADVANCE_K
  #ifndef LINEAR_ADVANCE_K
    #define LINEAR_ADVANCE_K 0.22
  #endif
  #define ADVANCE_K LINEAR_ADVANCE_K
#endif

// ---------------------------------------------------------------------------
// Arc Support & Buffers
// ---------------------------------------------------------------------------
#if ENABLED(DISABLE_ARC_SUPPORT)
  #undef ARC_SUPPORT
#endif

#undef BLOCK_BUFFER_SIZE
#if ALL(SDSUPPORT, DIRECT_STEPPING) || ALL(SPACE_SAVER_2560, INPUT_SHAPING)
  #define BLOCK_BUFFER_SIZE 8
#elif ENABLED(SPACE_SAVER_2560)
  #define BLOCK_BUFFER_SIZE 16
#else
  #define BLOCK_BUFFER_SIZE 32
#endif

#undef BUFSIZE
#if ENABLED(SPACE_SAVER_2560)
  #define BUFSIZE 16
#else
  #define BUFSIZE 32
#endif

// ---------------------------------------------------------------------------
// Advanced Pause / Filament Change (M600 / M701 / M702)
// ---------------------------------------------------------------------------
#ifndef ADVANCED_PAUSE_FEATURE
  #define ADVANCED_PAUSE_FEATURE
#endif
#define PAUSE_PARK_RETRACT_FEEDRATE        60
#define PAUSE_PARK_RETRACT_LENGTH           2
#undef FILAMENT_CHANGE_UNLOAD_FEEDRATE
#define FILAMENT_CHANGE_UNLOAD_FEEDRATE    20
#define FILAMENT_CHANGE_UNLOAD_ACCEL       25
#undef FILAMENT_CHANGE_UNLOAD_LENGTH
#if ENABLED(DIRECT_DRIVE_PRINTER)
  #define FILAMENT_CHANGE_UNLOAD_LENGTH    20
#elif ENABLED(MOUNTED_FILAMENT_SENSOR)
  #define FILAMENT_CHANGE_UNLOAD_LENGTH     5
#else
  #define FILAMENT_CHANGE_UNLOAD_LENGTH   100
#endif
#undef FILAMENT_CHANGE_SLOW_LOAD_FEEDRATE
#define FILAMENT_CHANGE_SLOW_LOAD_FEEDRATE  8
#undef FILAMENT_CHANGE_SLOW_LOAD_LENGTH
#define FILAMENT_CHANGE_SLOW_LOAD_LENGTH   15
#undef FILAMENT_CHANGE_FAST_LOAD_FEEDRATE
#define FILAMENT_CHANGE_FAST_LOAD_FEEDRATE 20
#define FILAMENT_CHANGE_FAST_LOAD_ACCEL    25
#undef FILAMENT_CHANGE_FAST_LOAD_LENGTH
#define FILAMENT_CHANGE_FAST_LOAD_LENGTH FILAMENT_CHANGE_UNLOAD_LENGTH
#undef ADVANCED_PAUSE_PURGE_FEEDRATE
#define ADVANCED_PAUSE_PURGE_FEEDRATE       5
#define ADVANCED_PAUSE_PURGE_LENGTH        50
#define ADVANCED_PAUSE_RESUME_PRIME         0
#define FILAMENT_UNLOAD_PURGE_RETRACT      13
#undef FILAMENT_UNLOAD_PURGE_DELAY
#define FILAMENT_UNLOAD_PURGE_DELAY      2000
#define FILAMENT_UNLOAD_PURGE_LENGTH        8
#define FILAMENT_UNLOAD_PURGE_FEEDRATE     25
#undef PAUSE_PARK_NOZZLE_TIMEOUT
#define PAUSE_PARK_NOZZLE_TIMEOUT         120
#define FILAMENT_CHANGE_ALERT_BEEPS        10
#define PAUSE_PARK_NO_STEPPER_TIMEOUT
#define PARK_HEAD_ON_PAUSE
#if DISABLED(SPACE_SAVER_2560)
  #define FILAMENT_LOAD_UNLOAD_GCODES
#endif
#define CONFIGURE_FILAMENT_CHANGE

// ---------------------------------------------------------------------------
// Trinamic Stepper Driver Tuning
// ---------------------------------------------------------------------------
#if HAS_TRINAMIC_CONFIG
  #if ANY(EZBOARD, EZBOARD_V2, SKR_E3_MINI_BOARD, DIY_TMCBOARD, SKR_E3_MINI_V3_0, SOVOL_SV06, SOVOL_SV06_PLUS, E3FREERUNS)
    #if AXIS_IS_TMC_CONFIG(X)
      #undef X_CURRENT
      #undef X_CURRENT_HOME
      #undef X_RSENSE
      #if X_MOTOR_CURRENT > 0
        #define X_CURRENT X_MOTOR_CURRENT
      #else
        #define X_CURRENT 600
      #endif
      #define X_CURRENT_HOME X_CURRENT
      #if ENABLED(SOVOL_SV06)
        #define X_RSENSE 0.15
      #else
        #define X_RSENSE 0.11
      #endif
    #endif

    #if AXIS_IS_TMC_CONFIG(Y)
      #undef Y_CURRENT
      #undef Y_CURRENT_HOME
      #undef Y_RSENSE
      #if ENABLED(CR10_S5) || ENABLED(CR10S_S5)
        #define Y_CURRENT 800
      #elif ENABLED(CR10_S4) || ENABLED(CR10S_S4)
        #define Y_CURRENT 700
      #elif Y_MOTOR_CURRENT > 0
        #define Y_CURRENT Y_MOTOR_CURRENT
      #else
        #define Y_CURRENT 600
      #endif
      #define Y_CURRENT_HOME Y_CURRENT
      #if ENABLED(SOVOL_SV06)
        #define Y_RSENSE 0.15
      #else
        #define Y_RSENSE 0.11
      #endif
    #endif

    #if AXIS_IS_TMC_CONFIG(Z)
      #undef Z_CURRENT
      #undef Z_CURRENT_HOME
      #undef Z_RSENSE
      #if ENABLED(DUAL_Z_MOTORS)
        #define Z_CURRENT 1000
      #elif Z_MOTOR_CURRENT > 0
        #define Z_CURRENT Z_MOTOR_CURRENT
      #else
        #define Z_CURRENT 700
      #endif
      #define Z_CURRENT_HOME Z_CURRENT
      #if ENABLED(SOVOL_SV06)
        #define Z_RSENSE 0.15
      #else
        #define Z_RSENSE 0.11
      #endif
    #endif

    #if AXIS_IS_TMC_CONFIG(E0)
      #undef E0_CURRENT
      #undef E0_RSENSE
      #if ENABLED(PANCAKE_STEPPER)
        #define E0_CURRENT 500
      #elif E0_MOTOR_CURRENT > 0
        #define E0_CURRENT E0_MOTOR_CURRENT
      #else
        #define E0_CURRENT 600
      #endif
      #if ANY(SOVOL_SV06, SOVOL_SV06_PLUS)
        #define E0_RSENSE 0.15
      #else
        #define E0_RSENSE 0.11
      #endif
    #endif
  #endif

  #if AXIS_IS_TMC_CONFIG(X2)
    #undef X2_CURRENT
    #undef X2_CURRENT_HOME
    #undef X2_RSENSE
    #define X2_CURRENT      800
    #define X2_CURRENT_HOME X2_CURRENT
    #define X2_RSENSE       0.11
  #endif

  #if AXIS_IS_TMC_CONFIG(Z2)
    #undef Z2_CURRENT
    #undef Z2_CURRENT_HOME
    #undef Z2_RSENSE
    #if ENABLED(DIY_TMCBOARD)
      #if ENABLED(DUAL_Z_MOTORS)
        #define Z2_CURRENT 1000
      #elif Z_MOTOR_CURRENT > 0
        #define Z2_CURRENT Z_MOTOR_CURRENT
      #else
        #define Z2_CURRENT 700
      #endif
    #else
      #define Z2_CURRENT 800
    #endif
    #define Z2_CURRENT_HOME Z2_CURRENT
    #define Z2_RSENSE       0.11
  #endif

  #if AXIS_IS_TMC_CONFIG(E1)
    #undef E1_CURRENT
    #undef E1_RSENSE
    #if ENABLED(PANCAKE_STEPPER)
      #define E1_CURRENT 500
    #elif E1_MOTOR_CURRENT > 0
      #define E1_CURRENT E1_MOTOR_CURRENT
    #else
      #define E1_CURRENT 600
    #endif
    #define E1_RSENSE 0.11
  #endif

  // Note: Default TMC UART slave addresses are defined and static_assert'd in
  // each upstream pins_*.h file (SKR Mini E3: 0/2/1/3, EZBoard V2 & E3FreeRuns:
  // 0/1/2/3, Sovol SV06: 3/3/3/3). The EZBoard V2 ENDER6 X/Y swap is applied in
  // pins_th3d.h after pins_TH3D_EZBOARD_V2.h's static_assert runs.

  // StealthChop / SpreadCycle defaults
  #if ENABLED(XY_SPREADCYCLE)
    #undef STEALTHCHOP_XY
  #endif
  #if ENABLED(Z_SPREADCYCLE)
    #undef STEALTHCHOP_Z
  #endif
  #if DISABLED(E_STEALTHCHOP)
    #undef STEALTHCHOP_E
  #endif

  // Chopper voltage timing
  #undef CHOPPER_TIMING
  #if ENABLED(PRINTER_VOLTAGE_12)
    #define CHOPPER_TIMING CHOPPER_DEFAULT_12V
  #else
    #define CHOPPER_TIMING CHOPPER_DEFAULT_24V
  #endif

  // Driver status monitoring & M122 debug
  #define MONITOR_DRIVER_STATUS
  #define CURRENT_STEP_DOWN 50
  #define REPORT_CURRENT_CHANGE
  #define STOP_ON_ERROR
  #define TMC_DEBUG

  // Sensorless homing
  #if ANY(X_AXIS_SENSORLESS_HOMING, Y_AXIS_SENSORLESS_HOMING)
    #define SENSORLESS_HOMING
    #if ENABLED(X_AXIS_SENSORLESS_HOMING)
      #define X_STALL_SENSITIVITY  X_SH_CALIBRATION
      #define X2_STALL_SENSITIVITY X_STALL_SENSITIVITY
    #endif
    #if ENABLED(Y_AXIS_SENSORLESS_HOMING)
      #define Y_STALL_SENSITIVITY  Y_SH_CALIBRATION
      #define Y2_STALL_SENSITIVITY Y_STALL_SENSITIVITY
    #endif
  #endif
#endif // HAS_TRINAMIC_CONFIG

// ---------------------------------------------------------------------------
// Miscellaneous TH3D Features
// ---------------------------------------------------------------------------
#ifndef NO_VOLUMETRICS
  #define NO_VOLUMETRICS
#endif

#if DISABLED(DWIN_CREALITY_LCD_JYERSUI)
  #ifndef NO_WORKSPACE_OFFSETS
    #define NO_WORKSPACE_OFFSETS
  #endif
#endif

#ifdef LDO_FILAMENT_UNLOAD_PIN
  #define CUSTOM_USER_BUTTONS
  #define BUTTON1_PIN           LDO_FILAMENT_UNLOAD_PIN
  #define BUTTON1_HIT_STATE     HIGH
  #define BUTTON1_WHEN_PRINTING true
  #define BUTTON1_GCODE         "M702 U100"
  #define BUTTON1_DESC          "Unloading Filament"
#endif

// Marlin 2.1.3 enables HOST_ACTION_COMMANDS & HOST_PROMPT_SUPPORT by default
#if ENABLED(DISABLE_ACTION_COMMANDS_SUPPORT) && DISABLED(BTT_TOUCH_SCREEN)
  #undef HOST_ACTION_COMMANDS
  #undef HOST_PROMPT_SUPPORT
  #undef HOST_STATUS_NOTIFICATIONS
#elif DISABLED(BTT_TOUCH_SCREEN)
  #undef HOST_PROMPT_SUPPORT
  #undef HOST_STATUS_NOTIFICATIONS
#endif

// Sovol SV06 / Plus mechanical gantry alignment
#if ANY(SOVOL_SV06, SOVOL_SV06_PLUS)
  #define MECHANICAL_GANTRY_CALIBRATION
  #define GANTRY_CALIBRATION_CURRENT       1100
  #define GANTRY_CALIBRATION_EXTRA_HEIGHT    15
  #define GANTRY_CALIBRATION_FEEDRATE       240
  #define GANTRY_CALIBRATION_COMMANDS_POST "G28"
#endif
