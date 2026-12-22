<div align="center">

# TH3D Unified 2 Firmware

**Streamlined, Reliability-Focused 3D Printer Firmware Built on Marlin 2.1.2.4**
Engineered by [TH3D Studio LLC](https://th3dstudio.com/) &middot; Hobart, Indiana

[![Get Firmware on TH3DStudio.com](https://img.shields.io/badge/Get_Unified_2_Firmware-TH3DStudio.com-db6c04?style=for-the-badge)](https://th3dstudio.com/product/unified-2-firmware-all-access/)
[![Free EZBoard Firmware](https://img.shields.io/badge/EZBoard_V1_%26_V2-Free_Download-008b9c?style=for-the-badge)](https://th3dstudio.com/support/products/article/ezboard-v1-and-v2-standard-firmware-download/)
[![TH3D Support Portal](https://img.shields.io/badge/Docs_%26_Guides-Support_Portal-006f7d?style=for-the-badge)](https://th3dstudio.com/support/)
[![TH3D Maker Community](https://img.shields.io/badge/Discourse_Forum-Maker_Community-181a1f?style=for-the-badge)](https://community.th3dstudio.com/)

</div>

---

> [!IMPORTANT]
> **How Unified 2 Distribution Works (GitHub vs. TH3DStudio.com)**
>
> This public GitHub repository tracks the **open-source Unified 2 base firmware (`Firmware/`)**, release changelogs, G-code utilities, LCD firmware, and the free **TH3D EZBoard** configs so all core code changes remain transparent and public.
>
> **Pre-configured, machine-tuned `Configuration.h` and `platformio.ini` packages** for supported third-party and stock printer boards are maintained privately and distributed exclusively on **[TH3DStudio.com](https://th3dstudio.com/product/unified-2-firmware-all-access/)**. Firmware packages for **TH3D EZBoard Lite V1 & EZBoard V2** boards remain **100% free** forever.

Unified 2 Firmware is engineered for stability and ease of setup on select 8-bit and 32-bit 3D printer control boards. If you are running an unsupported 3rd-party control board, we recommend upstream ["Vanilla" Marlin](https://marlinfw.org/).

---

## Where to Download Your Firmware

| Hardware / Package | Access | Where to Get It |
| :--- | :--- | :--- |
| **19+ Supported Printer & Aftermarket Boards**<br>*(Creality 8-Bit & 32-Bit V4.2.2 / V4.2.7 / Ender 3 S1 / Ender 5 S1 / Ender 7, BTT SKR E3 Mini V1–V3.0.1, Sovol, Kingroon, Anycubic, Voxelab, Zyltech, MKS Monster 8 V2)* | **All-Access Membership**<br>*(or complimentary 30-day pass with qualifying TH3D upgrades like EZABL™ NG & 12864 LCD Conversion Kits)* | [Unified 2 Firmware All-Access](https://th3dstudio.com/product/unified-2-firmware-all-access/) &middot; [My Account &rarr; Firmware &amp; STLs](https://th3dstudio.com/my-account/th3d-downloads/) |
| **TH3D EZBoard Lite V1 & EZBoard V2** | **100% Free Forever** | [EZFirmware Web Compiler](https://ezfirmware.th3dstudio.com/) &middot; [Standard Download](https://th3dstudio.com/support/products/article/ezboard-v1-and-v2-standard-firmware-download/) &middot; [DIY Download](https://th3dstudio.com/support/products/article/ezboard-v1-and-v2-diy-firmware-download/) &middot; [My Account](https://th3dstudio.com/my-account/th3d-downloads/) |
| **Unified 2 Printable STL Pack**<br>*(EZABL mounts, calibration gauges, bed leveling tests)* | **100% Free** | [Unified 2 STL Pack Download](https://th3dstudio.com/support/downloads/article/unified-2-stl-pack-%e2%80%93-ezabl-mounts-leveling-tests-more/) *(also see `Unified 2 STL Files.txt`)* |
| **Discontinued / Legacy EOL Boards**<br>*(1284p Melzi & legacy RAMPS archives)* | **Free As-Is Archive** | [Discontinued Firmware Downloads](https://th3dstudio.com/support/downloads/article/discontinued-unified-2-firmware-downloads/) |

---

## Compiling & Setup Guides

> [!WARNING]
> **Visual Studio Code + PlatformIO Only**
>
> Unified 2 Firmware is tested and supported **exclusively with Visual Studio Code and the PlatformIO extension**. **Arduino IDE is not tested or supported.** Do not install Auto Build Marlin when compiling Unified 2.

Start with our official step-by-step documentation on the TH3D Support Portal:

- [Unified 2 Firmware Ultimate Setup Guide](https://th3dstudio.com/support/help-guides/article/unified-2-firmware-ultimate-setup-guide/)
- [VSCode & PlatformIO Setup Guide](https://th3dstudio.com/support/help-guides/article/vscode-%e2%80%93-setup-guide-for-unified-2-and-marlin-2-firmware/)
- [32-Bit Board Compile & Flashing Guide](https://th3dstudio.com/support/help-guides/article/unified-2-firmware-32-bit-board-guide/)
- [8-Bit Board Compile & Flashing Guide](https://th3dstudio.com/support/help-guides/article/unified-2-firmware-8-bit-board-guide/)

---

## Community, Documentation & Technical Support

- **[TH3D Maker Community (Discourse Forum)](https://community.th3dstudio.com/)** — Our self-hosted, searchable maker forum for peer-to-peer 3D printer troubleshooting, Unified 2 / Marlin / Klipper configs, slicer profiles, build logs, and real-time voice/video channels *(replaces our retired third-party chat and social media groups)*.
- **[TH3D Support Portal](https://th3dstudio.com/support/)** — Official wiring diagrams, installation manuals, calibration guides, and troubleshooting documentation.
- **[Bug Reports & US Technician Support](https://th3dstudio.com/contact-us/?topic=support)** — Report reproducible firmware bugs or request technical support directly through our team. *(GitHub Issues are disabled on this repository because all engineering reports are tracked internally.)*

---

## Versioning & Repository Branches

- **Major/Minor Numbers** *(e.g. `2.98`)* indicate new printer additions and/or core feature updates.
- **Letter Suffixes** *(e.g. `2.98d`)* indicate targeted bugfixes or configuration patches.
- Review full patch histories on the [GitHub Releases](https://github.com/th3dstudio/UnifiedFirmware/releases) page *(source-only tags; assembled board ZIPs are hosted on TH3DStudio.com)*.

| Branch | Purpose |
| :--- | :--- |
| **`release`** | Official stable released base firmware matching current downloads on TH3DStudio.com |
| **`2.0.x`** | Active development & testing branch synced with releases and the EZFirmware Web Compiler |
| **`melzi-archive`** | Final read-only snapshot supporting end-of-life 1284p Melzi boards |

---

## Credits

TH3D Unified 2 Firmware is built on top of [Marlin Firmware](https://github.com/MarlinFirmware/Marlin). If you find Marlin useful, please consider supporting the upstream developers via [Donate to Marlin](https://marlinfw.org/meta/donate/).

This project is maintained by **TH3D Studio LLC** to provide dependable, easy-to-configure firmware for the 3D printing community. Support from our store, print farm, and repair services helps fund ongoing engineering and open-source maintenance.

Upstream Marlin core maintainers and contributors credited with Marlin 2:

- Scott Lahteine ([@thinkyhead](https://github.com/thinkyhead))
- Roxanne Neufeld ([@Roxy-3D](https://github.com/Roxy-3D))
- Chris Pepper ([@p3p](https://github.com/p3p))
- Bob Kuhn ([@Bob-the-Kuhn](https://github.com/Bob-the-Kuhn))
- João Brazio ([@jbrazio](https://github.com/jbrazio))
- Erik van der Zalm ([@ErikZalm](https://github.com/ErikZalm))

---

## Licenses

- **Firmware License (GPLv3):** Marlin and TH3D Unified 2 Firmware are published under the [GNU General Public License v3.0](Firmware/LICENSE) because we believe in open-source firmware development. If you distribute modified firmware binaries built from this code, you must comply with GPLv3 obligations and provide the corresponding source code.
- **STL File License:** TH3D-authored STL files are licensed strictly for personal customer use and may not be redistributed by other individuals or companies. Any STL file with separate licensing terms includes a license notice inside its archive.
