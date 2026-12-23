# TH3D Unified 2 Firmware — Core Marlin 2.1.3 Modifications

Upstream baseline: **Marlin `2.1.3`** (`1f3bcf236341b088251353026ab3757dd101e4d4`)

All TH3D customizations are isolated into **4 TH3D-owned files** so future Marlin upgrades take minutes instead of days and upstream `pins_*.h`, `ini/*.ini`, and `Configuration_adv.h` remain virtually untouched.

## TH3D-Owned Files (Zero Merge Conflicts)
- `ini/00_common.ini` — Extracted `[common]`, `[env]`, and `[env:include_tree]` from Marlin `2.1.3`'s `platformio.ini` so per-board `platformio.ini` files stay ~30 lines.
- `ini/th3d.ini` — All custom TH3D environments (`TH3D_EZBoard_V2`, `GD32F103RET6_v427_clone`, `mks_robin_nano_v1v2_kp3s`, Voxelab extras) and `{time}-UF2.bin` filename overrides.
- `Marlin/pins_th3d.h` — All TH3D hardware pin overrides (EZBoard V2, SKR Mini E3 V1–V3.0.1, Creality V4/FreeRuns/Clone, RAMPS/Chiron/CR-20, MKS Robin Mini/Nano, Monster 8 V2).
- `Marlin/Configuration_adv_th3d.h` — All TH3D `Configuration_adv.h` overrides (thermal protection, controller fans, auto-fans, babystepping, Linear Advance, Input Shaping, TMC currents/slave addresses, pauses, SD/LCD options).
- `Marlin/Configuration_backend.h` — Unified shared TH3D backend (absorbs the legacy `Configuration_speed.h`).
- `Marlin/_Bootscreen.h` — TH3D custom bootscreen bitmap.
- `Marlin/src/pins/gd32f1/pins_CREALITY_V427_CLONE.h` — Custom GD32F103RE V4.2.7 "V2" Clone board pins (distinct from upstream M4 `GD32F303RE`).

## Minimal Upstream Hooks (12 Small Files + Build/IDE Config)
- `platformio.ini` — Slim template referencing `ini/00_common.ini`, upstream `ini/*.ini`, and `ini/th3d.ini`.
- `Marlin/Configuration_adv.h` — **1 line** appended at bottom: `#include "Configuration_adv_th3d.h"`.
- `Marlin/Version.h` — TH3D branding (`TH3D_MARLIN_BASE "2.1.3"`, concise `SHORT_BUILD_VERSION` for 12864/2004 LCDs, `DETAILED_BUILD_VERSION` with `" (Marlin " TH3D_MARLIN_BASE ")"` for `M115`, `TH3DStudio.com`).
- `Marlin/src/core/boards.h` — **1 line** added: `BOARD_CREALITY_V427_CLONE` (`5072`).
- `Marlin/src/core/language.h` — **1 line**: `MARLIN_WEBSITE_URL "TH3DStudio.com"`.
- `Marlin/src/pins/pins.h` — `CREALITY_V427_CLONE` include, custom `env:` hints, friendly missing-printer error, and **1 hook**: `#include "../../pins_th3d.h"`.
- `Marlin/src/feature/x_twist.cpp` — Renamed global `lerp()` to `static float xatc_lerp()` to avoid LPC1769 toolchain `lerp` declaration conflict when `X_AXIS_TWIST_COMPENSATION` (`ABL_ENABLE`) is enabled.
- `Marlin/src/lcd/dwin/common/dwin_api.cpp` — **1 line**: DACAI MarlinUI text-background fix.
- `Marlin/src/lcd/language/language_en.h` — Customer-friendly string labels (`SD`, `Reset EEPROM`, `Filament Sensor`, `CRTouch`, `EZNeo`, `EZOffset Wizard`).
- `Marlin/src/lcd/menu/menu_main.cpp`, `menu_configuration.cpp`, `menu_advanced.cpp`, `menu_probe_level.cpp` — `DISABLE_TH3D_MODS`-guarded menu layout tweaks.
- `.vscode/extensions.json` — Blocks Auto Build Marlin recommendation.

## Dropped (Now Native in Marlin 2.1.3!)
- `Warnings.cpp` edits — replaced by native `NO_MAPLE_WARNING`, `NO_CREALITY_422_MCU_WARNING`, `NO_CREALITY_422_DRIVER_WARNING`.
- `pins_CREALITY_E3FREERUNS.h` / `BOARD_CREALITY_E3FREERUNS` — native as `BOARD_CREALITY_CR4NTXXC10` (`STM32F401RE_freeruns`).
- Custom `pins_CREALITY_F401.h` — native upstream (gains `EEPROM_EXCL_ZONE 916,926` protection).
- `menu_advanced.cpp` Input Shaping edit while moving (`#27248`) — native upstream.
- `pins_MKS_MONSTER8_common.h` `CR10_STOCKDISPLAY` — native upstream.
- `ini/avr.ini`, `ini/stm32f1.ini`, `ini/stm32f1-maple.ini`, `ini/stm32f4.ini` edits — all moved to `ini/th3d.ini`.
- Separate `Marlin/Configuration_speed.h` — folded into `Marlin/Configuration_backend.h`.
