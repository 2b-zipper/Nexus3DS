<div align="center">

<img src="img/logo_1.png" alt="Nexus3DS Logo" width="150">

# Nexus3DS

<p align="center">
  <em>Nintendo 3DS "Custom Firmware" Fork with Enhanced Features</em>
</p>

<p align="center">
  <a href="https://github.com/2b-zipper/Nexus3DS/releases"><img src="https://img.shields.io/github/downloads/2b-zipper/Nexus3DS/total?style=for-the-badge&logo=github&logoColor=white&color=0066cc" alt="GitHub Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPLv3-blue.svg?style=for-the-badge&logo=gnu&logoColor=white" alt="License"></a>
  <a href="https://github.com/2b-zipper/Nexus3DS/releases/latest"><img src="https://img.shields.io/github/v/release/2b-zipper/Nexus3DS?include_prereleases&style=for-the-badge&logo=tag&logoColor=white&color=orange" alt="Latest Release"></a>
  <a href="https://discord.gg/StUs5bsw2S"><img src="https://img.shields.io/badge/Discord-Join%20Us-5865F2?style=for-the-badge&logo=discord&logoColor=white" alt="Discord"></a>
</p>

<p align="center">
  <a href="https://github.com/LumaTeam/Luma3DS"><img src="https://img.shields.io/badge/Based%20on-Luma3DS-4ecdc4?style=flat-square" alt="Based on Luma3DS"></a>
  <a href="https://github.com/SciresM/boot9strap"><img src="https://img.shields.io/badge/Requires-boot9strap-ff6b6b?style=flat-square" alt="Requires boot9strap"></a>
</p>

</div>

<div align="center">

## Screenshots

| Configuration Menu | Rosalina Menu |
|:------------------:|:-------------:|
| ![Configuration menu screenshot](img/boot_menu_v010.png) | ![Rosalina menu screenshot](img/rosalina_menu_v010.png) |

</div>

## Description

**Nexus3DS** is an enhanced fork of Luma3DS that incorporates numerous community features and improvements. This project builds upon several Luma3DS forks, combining the best features while adding unique enhancements for an improved user experience.

## Limitations

**CTGP7** does not work with Nexus3DS.

The reason why is because there is an anti-cheat which prevent the use of Luma3DS forks. Which is a good thing to make sure the CTGP network is safe from cheaters.

**DO NOT BLAME PABLOMK7 FOR THIS**. We won't ask him to do something about this (such as whitelisting our firm), since he's already working on a ton of things, and adding that also mean taking responsibilities and such, and we don't want to disturb him for this. Thank for your understanding.

**Workaround**: you can use Luma's [Firm Payload Chainloader](https://github.com/LumaTeam/Luma3DS/wiki/Optional-features#firm-payload-chainloader) feature to be able to quickly choose to boot between Nexus3DS and Luma3DS depending of your needs. The best way would be to use [Fastboot3DS](https://github.com/derrekr/fastboot3DS/releases) allowing you to configure the boot order, buttons and such.

## Enhanced Features

**Configuration:**

* Modified Configuration menu layout and appearance
* Changed the configuration file name from `config.ini` to `nexusconfig.ini` to prevent conflicts with official Luma3DS
* Merged "Enable DSi external filters" option into "Enable loading external FIRMs and modules" option in configuration menu
* Re-added splash duration setting option in configuration menu (custom values also supported)
* Cut 3DS Wifi in sleep mode - *Original by [DullPointer](https://github.com/DullPointer/Luma3DS/commit/174ed486ab59bd249488c9035682fa7d058d1e80)*
* Customizable LCD backlight toggle shortcut (Does not work on old 2DS)
* Cut power to TWL Flashcards (in rosalina menu, system config, cut power to card slot) - *Original by [DullPointer](https://github.com/DullPointer/Luma3DS/commit/174ed486ab59bd249488c9035682fa7d058d1e80)*
* **HOME button simulation options** in Rosalina menu:
  * Toggle visibility of "Return to HOME Menu" option (useful if your HOME button is broken)
  * Enable/disable HOME button combo simulation
  * Configure key combo to simulate HOME button press  
  > **Note:** HOME button key combo only works inside applications, not on HOME Menu
* Day/Night mode allowing to change screens brightness, LEDs brightness and apply a screen filter at a desired time - *Original by [cooolgamer](https://github.com/cooolgamorg/Starlight3DS/commit/d0eb60bc21f464e7269dc7b93416e89423232de9) based on [DullPointer](https://github.com/DullPointer/Luma3DS_archive/commit/54cdedce2a55b8deae730d0af077ee2907f0444b)*

**Rosalina menu:**

* Modified Rosalina menu layout and appearance
* Time display in Rosalina menu (with 12/24 hours format) - *Original by [suprdratts/hide0123](https://github.com/suprdratts/Luma3DS/commit/766173d65eeb52baac90e9e68b456ad93ebaab7b)*
* Volume display in Rosalina menu - *Original by [DullPointer](https://github.com/DullPointer/Luma3DS_archive/commit/dc636d82492d1e87eb51785fa7f2a98617e7ece9)*
* N3DS clock + L2 status display in Rosalina menu - *Original by [DullPointer](https://github.com/DullPointer/Luma3DS/commit/2dbfa8b5c9b719b7f3056691f54332f42da6de8d)*
* Toggle wifi shortcut using the start button
* Detailed screen brightness adjustment - *Original by [DullPointer](https://github.com/DullPointer/Luma3DS/commit/83e8d471a377bc6960fae00d6694f5fe86dcca42)*
* Screen filters menu revamp: move presets to "advanced" menu which is now the main menu.
* Title ID display in System info

**3NX Sysplugin loading** *by [@Blurro](https://github.com/Blurro)*

* Get sysplugins from [this repository](https://github.com/Blurro/MENU-Sysplugin-3DS)
* Refer to [this repository](https://github.com/Blurro/3NX-Plugin-DevKit) for technical explainations

**Screenshots**

* Screenshots include title ID in filename
* Save screenshots in date or titleID folders
* Combine top/bottom screenshots

**3GX Plugins:**

* Plugin selector - *Original by [Tekito-256](https://github.com/Tekito-256/Luma3DS)*  
  > **Note:** To access the plugin selector after setting a default plugin, hold the **Select** button while launching a game
* Plugin Watcher - *Original by [Tekito-256](https://github.com/Tekito-256/Luma3DS)*  
  > **Note:** Monitors and alerts on potentially sensitive plugin operations (file/directory deletion, network connections, camera access). When enabled, displays a confirmation dialog allowing you to continue or block the operation
* Support for v0.5.x 3GX plugin loading - *Original by [Tekito-256](https://github.com/Tekito-256/Luma3DS)*

**Misc features**

* Set the number of Play Coins - *Original by [Gruetzig](https://github.com/Gruetzig/Luma3DS/commit/1e329b55dade61ba74a0bb1cc6e59d2504d0bde1)*
* Logo.bin override in luma/logo.bin - *Original by [Pixel-Pop](https://github.com/Pixel-Pop/Luma3DS/commit/d225d9fa507dcccce3a6c86d0a38f7998f39b7a2)*
* Random little messages in the arm11/9 exception handler :)

**Expert Zone:**

* To toggle hidden options quickly, you can use the Konami code (Nexus flavor) in the luma configuration menu.
  > **WARNING:** These are advanced options not meant to be used by regular users, use carefully! \
  > **Note:** Konami code (Nexus flavor): Last 2 button presses (B+A) are replaced with DPAD DOWN+RIGHT.
* No errdisp + instant reboot option - Press A+B+X+Y+Start to instantly reboot - *Original by [cooolgamer](https://github.com/cooolgamer)*
  > **Note:** Using instant reboot may corrupt your SD card
* Experimental faster boot time for big sd cards
  > **Note:** Using this may corrupt your SD card if full

**Original features and documentation:**

For detailed information, please refer to the [official Luma3DS documentation](https://github.com/LumaTeam/Luma3DS/wiki) and [README](https://github.com/LumaTeam/Luma3DS/blob/master/README.md).

## Installation and Requirements

**Nexus3DS** requires [boot9strap](https://github.com/SciresM/boot9strap) to run.

Once boot9strap has been installed, simply download the latest `boot.firm` and `boot.3nr` file from the [releases page](https://github.com/2b-zipper/Nexus3DS/releases/latest) and place it on the root of your SD card to "install" or upgrade Nexus3DS. Replace any existing `boot.firm` file if necessary. <br>After an update, you may delete old `boot.*.3nr` files if you do not intend to switch to an older version. This file exists for Sysplugin repairing.

To build from source, see [Building from source](#building-from-source) below.

## Quick Start

1. Install [boot9strap](https://github.com/SciresM/boot9strap) on your 3DS
2. Build Nexus3DS from source (see [Building from source](#building-from-source))
3. Place the resulting `boot.firm` file on the root of your SD card
4. Configuration menu: Press <kbd>Select</kbd> at boot
5. Rosalina overlay menu: <kbd>L+Down+Select</kbd> (default combo)

**Basic Usage:**
- **Configuration menu**: Press <kbd>Select</kbd> at boot - config stored in `/luma/nexusconfig.ini`
- **Chainloader menu**: Press <kbd>Start</kbd> at boot - payloads go in `/luma/payloads/*.firm`
- **Rosalina menu**: <kbd>L+Down+Select</kbd> (default combo)
- **Home button simulation**: <kbd>R+Select</kbd> (default combo, if enabled in settings)

## Maintainers

**Original Luma3DS:**
* **[@TuxSH](https://github.com/TuxSH)**: lead developer, created and maintains most features of the project. Joined in 2016
* **[@AuroraWright](https://github.com/AuroraWright)**: author of the project, implemented the core features (most of the baremetal boot settings menu and firmware loading code) with successful design decisions that made the project popular. Created the project in 2015, currently inactive
* **[@PabloMK7](https://github.com/PabloMK7)**: maintainer of the plugin loader feature merged for the v13.0 release. Joined in 2023

**Nexus3DS:**
* **[@2b-zipper](https://github.com/2b-zipper)**
* **[@cooolgamer](https://github.com/cooolgamer)**
* **[@Alexyo21](https://github.com/Alexyo21)**
* **[@Core-2-Extreme](https://github.com/Core-2-Extreme)**
* **[@Blurro](https://github.com/Blurro)**

*See also: [People who made this fork possible](#credits)*

## Known Issues

**Luma3DS (inherited issues):**
* **Cheat engine crashes with some games** (especially Pokémon): Due to a race condition in Nintendo's Kernel11. Use dedicated game plugins as alternative.
* **Games may react to Rosalina button combo**: Change the combo in "Miscellaneous options" → "Save settings" to work around this.
* **Console may stay stuck in sleep mode**.
* **Some games freezes after using the rosalina menu**.

**Nexus3DS specific:**
* **Volume indicator doesn't show the volume override**: Long story short there was a git conflict causing this again and I didn't bother fixing it - cooolgamer
* **[Dev branch] Day/Night mode LEDs brightness overide doesn't apply properly**: It's caused by a conflict with the Luma one. This bug also causes the LEDs to turn back on if they're set to 0% and the console is entering sleep mode. This will get fixed soon:tm:.

## Building from source

To build Luma3DS, the following is needed:
* git
* [makerom](https://github.com/jakcron/Project_CTR) in `$PATH`
* [firmtool](https://github.com/TuxSH/firmtool) installed
* up-to-date devkitARM and libctru:
    * install `dkp-pacman` (or, for distributions that already provide pacman, add repositories): https://devkitpro.org/wiki/devkitPro_pacman
    * install packages from `3ds-dev` metapackage: `sudo dkp-pacman -S 3ds-dev --needed`
    * while libctru and Luma3DS releases are kept in sync, you may have to build libctru from source for non-release Luma3DS commits

While Luma3DS releases are bundled with `3ds-hbmenu`, Luma3DS actually compiles into one single file: `boot.firm`. Just copy it over to the root of your SD card ([ftpd](https://github.com/mtheall/ftpd) is the easiest way to do so), and you're done.

## Licensing
This software is licensed under the terms of the GPLv3. You can find a copy of the license in the LICENSE.txt file.

Files in the GDB stub are instead triple-licensed as MIT or "GPLv2 or any later version", in which case it's specified in the file header. PM, SM, PXI reimplementations are also licensed under MIT.

## Credits

Nexus3DS is based on the work of many talented developers from the original Luma3DS project and various community forks.

For a complete list of contributors and acknowledgments, please refer to the [official Luma3DS credits](https://github.com/LumaTeam/Luma3DS/blob/master/README.md#credits).

**People who made this fork possible (in no particular order):**
- **[@DullPointer](https://github.com/DullPointer)** - Additional features ([Source Repository](https://github.com/DullPointer/Luma3DS_archive))
- **Nutez** and **Sono** - Original Day / Night mode feature
- **[@Tekito-256](https://github.com/Tekito-256)** - Plugin Selector ([Source Repository](https://github.com/Tekito-256/Luma3DS))
- **[@Gruetzig](https://github.com/Gruetzig)** - Playcoin maxing ([Source Repository](https://github.com/Gruetzig/Luma3DS))
- **[@cooolgamer](https://github.com/cooolgamer)** - Power options ([Source Repository](https://github.com/cooolgamorg/CustomLuma3DS))
- **[@suprdratts](https://github.com/suprdratts)** - Rosalina menu time (by [@hide0123](https://github.com/hide0123)) ([Source Repository](https://github.com/suprdratts/Luma3DS))
- **[@Pixel-Pop](https://github.com/Pixel-Pop)** - Logo.bin loader ([Source Repository](https://github.com/Pixel-Pop/Luma3DS))

---

**For detailed documentation, troubleshooting, and comprehensive information, please visit the [official Luma3DS repository](https://github.com/LumaTeam/Luma3DS) and [wiki](https://github.com/LumaTeam/Luma3DS/wiki).**
