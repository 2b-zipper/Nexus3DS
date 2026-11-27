#include <stdint.h>
#include <math.h>
#include <3ds.h>
#include "menus.h"
#include "redshift/redshift.h"
#include "redshift/colorramp.h"
#include "menu.h"
#include "menus/screen_filters.h"
#include "draw.h"
#include "memory.h"
#include "fmt.h"
#include "luma_config.h"
#include "menus/sysconfig.h"

/*
  CTR_Redshift - redshift for Nintendo 3DS
  Copyright (C) 2017-2018 Sono - 2026 cooolgamer
   
   This program is free software: you can redistribute it and/or modify  
   it under the terms of the GNU General Public License as   
   published by the Free Software Foundation, either version 3, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful, but 
   WITHOUT ANY WARRANTY; without even the implied warranty of 
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU 
   General Lesser Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program. If not, see <http://www.gnu.org/licenses/>.
*/

/*
  Redshift - https://github.com/jonls/redshift
  
   Redshift is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   Redshift is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with Redshift.  If not, see <http://www.gnu.org/licenses/>.

   Copyright (c) 2009-2017  Jon Lund Steffensen <jonlst@gmail.com>
*/

bool nightLightSettingsRead = false;
bool nightLightEnabled = false;
bool nightLightOverride = false;
bool lightModeActive = false;
bool nightModeActive = false;

static char nightLightMainMenuBuf[128 + 1];
static char nightLightSubMenuBuf[128 + 1];

daynight_settings DayNightSettings = {
    .enabled = false,
    .light_startmin = 510,
    .night_startmin = 1170,
};

daynight_mode DayMode = {
    .flags = 0,
    .brightness_level = 4,
    .led_brightness = 100,
    .screen_temperature = NEUTRAL_TEMP / 100,
};

daynight_mode NightMode = {
    .flags = 0,
    .brightness_level = 1,
    .led_brightness = 10,
    .screen_temperature = 4200 / 100,
};

bool Redshift_IsDisabled(void) {
    return !DayNightSettings.enabled;
}

void Redshift_ApplyNightLightSettings(void)
{
    if (!DayNightSettings.enabled)
    {
        SysConfigMenu_ApplyLedMasterBrightnessOverrideValue(lumaMcuConfig.ledMasterBrightnessOverride);
        return;
    }

    if(!nightLightOverride)
    {
        u64 timeInSeconds = osGetTime() / 1000;
        u64 dayTime = timeInSeconds % 86400;
        u16 minuteOfDay = (dayTime / 60) % 1440;

        if (minuteOfDay >= DayNightSettings.night_startmin || minuteOfDay < DayNightSettings.light_startmin)
        {
            ApplyNightMode();
        }
        else
        {
            ApplyLightMode();
        }
    }
    else
    {
        if (lightModeActive)
        {
            ApplyLightMode();
        }
        else if(nightModeActive)
        {
            ApplyNightMode();
        }
    }
}

bool Redshift_ReadNightLightSettings(void)
{
    if (nightLightSettingsRead)
        return true;

    s64 out;
    u32 dayNightSettings, lightMode, nightMode;

    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x170)))
        return false;
    dayNightSettings = (u32)out;
    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x171)))
        return false;
    lightMode = (u32)out;
    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x172)))
        return false;
    nightMode = (u32)out;

    DayNightSettings.enabled = dayNightSettings & 1u;
    DayNightSettings.light_startmin = (dayNightSettings >> 1) & 0xFFFu;
    DayNightSettings.night_startmin = (dayNightSettings >> 13) & 0xFFFu;
    DayMode.flags = lightMode & 0xFFu;
    DayMode.brightness_level = (lightMode >> 8) & 0xFFu;
    DayMode.led_brightness = (lightMode >> 16) & 0xFFu;
    DayMode.screen_temperature = (lightMode >> 24) & 0xFFu;
    NightMode.flags = nightMode & 0xFFu;
    NightMode.brightness_level = (nightMode >> 8) & 0xFFu;
    NightMode.led_brightness = (nightMode >> 16) & 0xFFu;
    NightMode.screen_temperature = (nightMode >> 24) & 0xFFu;

    DayNightSettings.enabled = !!DayNightSettings.enabled;
    if (DayNightSettings.light_startmin >= 1440)
        DayNightSettings.light_startmin = 510;
    if (DayNightSettings.night_startmin >= 1440)
        DayNightSettings.night_startmin = 1170;
    if (DayMode.screen_temperature < 10 || DayMode.screen_temperature > 251)
        DayMode.screen_temperature = NEUTRAL_TEMP / 100;
    if (NightMode.screen_temperature < 10 || NightMode.screen_temperature > 251)
        NightMode.screen_temperature = 4200 / 100;
    if (DayMode.led_brightness > 100)
        DayMode.led_brightness = 100;
    if (NightMode.led_brightness > 100)
        NightMode.led_brightness = 100;
    if (DayMode.brightness_level < 1 || DayMode.brightness_level > 5)
        DayMode.brightness_level = 3;
    if (NightMode.brightness_level < 1 || NightMode.brightness_level > 5)
        NightMode.brightness_level = 1;

    nightLightEnabled = DayNightSettings.enabled;
    return true;
}

static void ApplyMode(const daynight_mode *mode, bool isLightMode)
{
    u8 ledOverride = PctOverride_SetPercentage(PctOverride_SetEnabled(PCT_OVERRIDE_UNSET, true), mode->led_brightness);
    SysConfigMenu_ApplyLedMasterBrightnessOverrideValue(ledOverride);

    // Change color temp, refer to ScreenFiltersMenu_RestoreSettings() from screen_filters.c
    // tldr: make sure gsp properly has time to proceed or you get funny graphical glitches
    svcSleepThread(20 * 1000 * 1000LL);
    svcKernelSetState(0x10000, 2);
    svcSleepThread(5 * 1000 * 100LL);

    ScreenFiltersMenu_ApplyTemperature(mode->screen_temperature * 100);

    svcKernelSetState(0x10000, 2);
    svcSleepThread(5 * 1000 * 100LL);


    if (mode->brightness_level >= 1 && mode->brightness_level <= 5)
    {
        backlight_controls s_backlight = {
            .abl_enabled = 0,
            .brightness_level = 0
        };

        cfguInit();
        CFG_GetConfigInfoBlk8(sizeof(backlight_controls), 0x50001, &s_backlight);            
        if(s_backlight.brightness_level != mode->brightness_level)
        {
            s_backlight.brightness_level = mode->brightness_level;
            CFG_SetConfigInfoBlk8(sizeof(backlight_controls), 0x50001, &s_backlight);
        }
        cfguExit();
    }

    lightModeActive = isLightMode;
    nightModeActive = !isLightMode;
}

void ApplyLightMode(void)
{
    ApplyMode(&DayMode, true);
}

void ApplyNightMode(void)
{
    ApplyMode(&NightMode, false);
}

void Redshift_UpdateNightLightStatuses(void)
{
    char statusBuf[64];
    sprintf(statusBuf, ": %s%s", 
    lightModeActive ? "[Light" : "[Night", 
    nightLightOverride ? " Single Mode]" : " Switch Mode]");

    sprintf(nightLightMainMenuBuf, "Screen filters%s", (nightLightSettingsRead && nightLightEnabled) ? statusBuf : "...");
    sprintf(nightLightSubMenuBuf, "Night/Light Config%s", (nightLightSettingsRead && nightLightEnabled) ? statusBuf : ": [Disabled]");

    rosalinaMenu.items[1].title = nightLightMainMenuBuf;
    screenFiltersMenu.items[13].title = nightLightSubMenuBuf;
}

static void Redshift_AdjustSetting(int sel, int direction)
{
    daynight_mode *mode;

    switch (sel)
    {
        case 0:
            DayNightSettings.enabled = !DayNightSettings.enabled;
            nightLightEnabled = DayNightSettings.enabled;
            Redshift_UpdateNightLightStatuses();
            break;
        case 1:
            mode = &DayMode;
            goto adjust_brightness;
        case 5:
            mode = &NightMode;
adjust_brightness:
            mode->brightness_level = 1 + (mode->brightness_level - 1 + 5 + direction) % 5;
            break;
        case 2:
            mode = &DayMode;
            goto adjust_led_brightness;
        case 6:
            mode = &NightMode;
adjust_led_brightness:
            if (direction > 0)
                mode->led_brightness = mode->led_brightness > 95 ? 0 : mode->led_brightness + 5;
            else
                mode->led_brightness = mode->led_brightness < 5 ? 100 : mode->led_brightness - 5;
            break;
        case 3:
            if (direction > 0)
                DayMode.screen_temperature = DayMode.screen_temperature >= 251 ? 10 : DayMode.screen_temperature + 1;
            else
                DayMode.screen_temperature = DayMode.screen_temperature <= 10 ? 251 : DayMode.screen_temperature - 1;
            break;
        case 7:
            if (direction > 0)
                NightMode.screen_temperature = NightMode.screen_temperature >= 251 ? 10 : NightMode.screen_temperature + 1;
            else
                NightMode.screen_temperature = NightMode.screen_temperature <= 10 ? 251 : NightMode.screen_temperature - 1;
            break;
    }
}

static void Redshift_AdjustTime(int sel, bool minute, int direction)
{
    u16 *value;

    if (sel == 4)
        value = &DayNightSettings.light_startmin;
    else
        value = &DayNightSettings.night_startmin;

    if (minute)
    {
        u16 hour = *value / 60;
        u16 currentMinute = *value % 60;
        currentMinute = (currentMinute + 60 + 5 * direction) % 60;
        *value = hour * 60 + currentMinute;
    }
    else
        *value = (*value + 1440 + 60 * direction) % 1440;
}

void Redshift_ConfigureNightLightSettings(void)
{
    Draw_Lock();
    Draw_ClearFramebuffer();
    Draw_FlushFramebuffer();
    Draw_Unlock();

    int sel = 0;
    bool timeEdit = false;
    bool minuteSelected = false;
    char fmtbuf[0x40];

    do
    {
        u32 pressed = waitInputWithTimeout(1000);

        if (pressed & DIRECTIONAL_KEYS)
        {
            if (timeEdit)
            {
                if (pressed & KEY_LEFT)
                    minuteSelected = false;
                else if (pressed & KEY_RIGHT)
                    minuteSelected = true;
                else if (pressed & KEY_UP)
                    Redshift_AdjustTime(sel, minuteSelected, 1);
                else if (pressed & KEY_DOWN)
                    Redshift_AdjustTime(sel, minuteSelected, -1);
            }
            else if(pressed & KEY_DOWN)
            {
                if (++sel > 8) sel = 0;
            }
            else if(pressed & KEY_UP)
            {
                if (--sel < 0) sel = 8;
            }
            else if (pressed & KEY_RIGHT)
            {
                if (sel != 4 && sel != 8)
                    Redshift_AdjustSetting(sel, 1);
            }
            else if (pressed & KEY_LEFT)
            {
                if (sel != 4 && sel != 8)
                    Redshift_AdjustSetting(sel, -1);
            }
        }
        else if (pressed & KEY_A)
        {
            if (sel == 4 || sel == 8)
            {
                timeEdit = !timeEdit;
                minuteSelected = false;
            }
        }
        else if (pressed & KEY_START)
        {
            nightLightSettingsRead = true;
            Redshift_UpdateNightLightStatuses();
            LumaConfig_SaveSettings();
            break;
        }
        else if (pressed & KEY_X) {
            nightLightOverride = !nightLightOverride;
            Redshift_UpdateNightLightStatuses();
        }
        else if (pressed & KEY_B) {
            if(timeEdit) {
                timeEdit = false;
                minuteSelected = false;
            } else {
                break;
            }
        }

        Draw_Lock();
        Draw_DrawMenuFrame("Night/Light mode configuration");
        u32 posY = 40;

        sprintf(fmtbuf, "%c Enable day/night mode: %s", (sel == 0 ? '>' : ' '), DayNightSettings.enabled ? "[ENaboled]" : "[Disabled]");
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        posY = Draw_DrawString(10, posY, COLOR_TITLE, "Light mode:") + SPACING_Y;

        sprintf(fmtbuf, "%c Light Mode brightness: %i             ", (sel == 1 ? '>' : ' '), DayMode.brightness_level);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Light Mode LED brightness: %u%%  ", (sel == 2 ? '>' : ' '), DayMode.led_brightness);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Light Mode temperature: %uK ", (sel == 3 ? '>' : ' '), DayMode.screen_temperature * 100);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Light Mode start time: ", (sel == 4 ? '>' : ' '));
        Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf);
        // I aien't making it do math for the X coordinates, do it yourself
        Draw_DrawFormattedString(160, posY,
            timeEdit && sel == 4 && !minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(DayNightSettings.light_startmin / 60));
        Draw_DrawString(172, posY, COLOR_WHITE, ":");
        Draw_DrawFormattedString(178, posY,
            timeEdit && sel == 4 && minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(DayNightSettings.light_startmin % 60));
        posY += SPACING_Y;

        posY = Draw_DrawString(10, posY, COLOR_TITLE, "Night mode:") + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode brightness: %i             ", (sel == 5 ? '>' : ' '), NightMode.brightness_level);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode LED brightness: %u%%  ", (sel == 6 ? '>' : ' '), NightMode.led_brightness);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode temperature: %uK ", (sel == 7 ? '>' : ' '), NightMode.screen_temperature * 100);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode start time: ", (sel == 8 ? '>' : ' '));
        Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf);
        Draw_DrawFormattedString(160, posY,
            timeEdit && sel == 8 && !minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(DayNightSettings.night_startmin / 60));
        Draw_DrawString(172, posY, COLOR_WHITE, ":");
        Draw_DrawFormattedString(178, posY,
            timeEdit && sel == 8 && minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(DayNightSettings.night_startmin % 60));
        posY += SPACING_Y * 2;

        if (timeEdit)
            posY = Draw_DrawString(10, posY, COLOR_GRAY, "Left/Right to select. Up/Down to change it.") + SPACING_Y;
        else
            posY = Draw_DrawString(10, posY, COLOR_GRAY, "Up/Down to navigate. Left/Right to adjust") + SPACING_Y;
        posY = Draw_DrawString(10, posY, COLOR_GRAY, "A to edit time. START to save. B to exit.") + SPACING_Y;
        Draw_DrawString(10, posY, COLOR_WHITE, "X to freeze time check until reboot: ");
        if (nightLightOverride) {
            // again, do the math
            posY = Draw_DrawString(232, posY, COLOR_GREEN, "ON ") + SPACING_Y;
        } else {
            posY = Draw_DrawString(232, posY, COLOR_RED, "OFF") + SPACING_Y;
        }

        // That's not true yet, have to implement it lol
        posY = Draw_DrawString(10, posY, COLOR_RED, "WARNING: other screen filter options and LED\noverride menus are unavailable when enabled.") + SPACING_Y;

        Draw_FlushFramebuffer();
        Draw_Unlock();
    }
    while (!menuShouldExit);

    //leaving a note here: can't apply changes in the rosalina menu or you can get funny gpu glitches
}
