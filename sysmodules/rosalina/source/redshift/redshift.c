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

daynight_settings dayNightSettings = {
    .enabled = false,
    .light_startmin = 510,
    .night_startmin = 1170,
};

daynight_mode dayMode = {
    .flags = 0,
    .brightness_level = 4,
    .led_brightness = 100,
    .screen_temperature = NEUTRAL_TEMP / 100,
};

daynight_mode nightMode = {
    .flags = 0,
    .brightness_level = 1,
    .led_brightness = 10,
    .screen_temperature = 4200 / 100,
};

bool Redshift_IsDisabled(void) {
    return !dayNightSettings.enabled;
}

u16 Redshift_GetActiveScreenTemperature(void)
{
    if (!nightLightEnabled)
        return 0;

    if (lightModeActive)
        return dayMode.screen_temperature * 100;
    if (nightModeActive)
        return nightMode.screen_temperature * 100;

    return 0;
}

void Redshift_ApplyNightLightSettings(bool menuOpened)
{
    if (!dayNightSettings.enabled)
    {
        SysConfigMenu_ApplyLedMasterBrightnessOverrideValue(lumaMcuConfig.ledMasterBrightnessOverride);
        return;
    }

    if(!nightLightOverride)
    {
        u64 timeInSeconds = osGetTime() / 1000;
        u64 dayTime = timeInSeconds % 86400;
        u16 minuteOfDay = (dayTime / 60) % 1440;

        if (minuteOfDay >= dayNightSettings.night_startmin || minuteOfDay < dayNightSettings.light_startmin)
        {
            ApplynightMode(menuOpened);
        }
        else
        {
            ApplyLightMode(menuOpened);
        }
    }
    else
    {
        if (lightModeActive)
        {
            ApplyLightMode(menuOpened);
        }
        else if(nightModeActive)
        {
            ApplynightMode(menuOpened);
        }
    }
}

void Redshift_ReadNightLightSettings(void)
{
    if (nightLightSettingsRead)
        return;

    s64 out;
    u32 regDayNightSettings, regLightMode, regnightMode;

    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x170)))
        return;
    regDayNightSettings = (u32)out;
    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x171)))
        return;
    regLightMode = (u32)out;
    if (R_FAILED(svcGetSystemInfo(&out, 0x10000, 0x172)))
        return;
    regnightMode = (u32)out;

    dayNightSettings.enabled = regDayNightSettings & 1u;
    dayNightSettings.light_startmin = (regDayNightSettings >> 1) & 0xFFFu;
    dayNightSettings.night_startmin = (regDayNightSettings >> 13) & 0xFFFu;
    dayMode.flags = regLightMode & 0xFFu;
    dayMode.brightness_level = (regLightMode >> 8) & 0xFFu;
    dayMode.led_brightness = (regLightMode >> 16) & 0xFFu;
    dayMode.screen_temperature = (regLightMode >> 24) & 0xFFu;
    nightMode.flags = regnightMode & 0xFFu;
    nightMode.brightness_level = (regnightMode >> 8) & 0xFFu;
    nightMode.led_brightness = (regnightMode >> 16) & 0xFFu;
    nightMode.screen_temperature = (regnightMode >> 24) & 0xFFu;

    dayNightSettings.enabled = !!dayNightSettings.enabled;
    if (dayNightSettings.light_startmin >= 1440)
        dayNightSettings.light_startmin = 510;
    if (dayNightSettings.night_startmin >= 1440)
        dayNightSettings.night_startmin = 1170;
    if (dayMode.screen_temperature < 10 || dayMode.screen_temperature > 251)
        dayMode.screen_temperature = NEUTRAL_TEMP / 100;
    if (nightMode.screen_temperature < 10 || nightMode.screen_temperature > 251)
        nightMode.screen_temperature = 4200 / 100;
    if (dayMode.led_brightness > 100)
        dayMode.led_brightness = 100;
    if (nightMode.led_brightness > 100)
        nightMode.led_brightness = 100;
    if (dayMode.brightness_level > 5)
        dayMode.brightness_level = 3;
    if (nightMode.brightness_level > 5)
        nightMode.brightness_level = 1;

    nightLightEnabled = dayNightSettings.enabled;
    nightLightSettingsRead = true;
    return;
}

static void ApplyMode(const daynight_mode *mode, bool isLightMode, bool menuOpened)
{
    lightModeActive = isLightMode;
    nightModeActive = !isLightMode;

    // [TODO] this but better
    u8 ledOverride = PctOverride_SetPercentage(PctOverride_SetEnabled(PCT_OVERRIDE_UNSET, true), mode->led_brightness);
    SysConfigMenu_ApplyLedMasterBrightnessOverrideValue(ledOverride);

    if(menuOpened){
        ScreenFiltersMenu_ApplyCurrentSettings();
    } else {
        ScreenFiltersMenu_RestoreSettings();
    }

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

}

void ApplyLightMode(bool menuOpened)
{
    ApplyMode(&dayMode, true, menuOpened);
}

void ApplynightMode(bool menuOpened)
{
    ApplyMode(&nightMode, false, menuOpened);
}

void Redshift_UpdateNightLightStatuses(void)
{
    char statusBuf[64];
    sprintf(statusBuf, ": %s%s", 
    lightModeActive ? "[Day" : "[Night", 
    nightLightOverride ? " Single Mode]" : " Switch Mode]");

    sprintf(nightLightMainMenuBuf, "Screen filters%s", (nightLightSettingsRead && nightLightEnabled) ? statusBuf : "...");
    sprintf(nightLightSubMenuBuf, "Day/Night Config%s", (nightLightSettingsRead && nightLightEnabled) ? statusBuf : ": [Disabled]");

    rosalinaMenu.items[1].title = nightLightMainMenuBuf;
    screenFiltersMenu.items[13].title = nightLightSubMenuBuf;
}

static void Redshift_AdjustSetting(int sel, int direction)
{
    daynight_mode *mode;

    switch (sel)
    {
        case 0:
            dayNightSettings.enabled = !dayNightSettings.enabled;
            nightLightEnabled = dayNightSettings.enabled;
            Redshift_UpdateNightLightStatuses();
            break;
        case 1:
            mode = &dayMode;
            goto adjust_brightness;
        case 5:
            mode = &nightMode;
adjust_brightness:
            mode->brightness_level = (mode->brightness_level + 6 + direction) % 6;
            break;
        case 2:
            mode = &dayMode;
            goto adjust_led_brightness;
        case 6:
            mode = &nightMode;
adjust_led_brightness:
            if (direction > 0)
                mode->led_brightness = mode->led_brightness > 95 ? 0 : mode->led_brightness + 5;
            else
                mode->led_brightness = mode->led_brightness < 5 ? 100 : mode->led_brightness - 5;
            break;
        case 3:
            if (direction > 0)
                dayMode.screen_temperature = dayMode.screen_temperature >= 251 ? 10 : dayMode.screen_temperature + 1;
            else
                dayMode.screen_temperature = dayMode.screen_temperature <= 10 ? 251 : dayMode.screen_temperature - 1;
            break;
        case 7:
            if (direction > 0)
                nightMode.screen_temperature = nightMode.screen_temperature >= 251 ? 10 : nightMode.screen_temperature + 1;
            else
                nightMode.screen_temperature = nightMode.screen_temperature <= 10 ? 251 : nightMode.screen_temperature - 1;
            break;
    }
}

static void Redshift_AdjustTime(int sel, bool minute, int direction)
{
    u16 *value;

    if (sel == 4)
        value = &dayNightSettings.light_startmin;
    else
        value = &dayNightSettings.night_startmin;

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
        // The menu takes a while to display because it's waiting for input before displaying.
        // What's odd is that fixing it by handling the input after drawing makes the console take a while to shut down??
        // Can someone hire a wizard to explain this?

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
        Draw_DrawMenuFrame("Day/Night mode configuration");
        u32 posY = 40;

        sprintf(fmtbuf, "%c Enable day/night mode: %s", (sel == 0 ? '>' : ' '), dayNightSettings.enabled ? "[ENaboled]" : "[Disabled]");
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y * 2;

        posY = Draw_DrawString(10, posY, COLOR_TITLE, "Day mode:") + SPACING_Y;

        if(dayMode.brightness_level > 0) {
            sprintf(fmtbuf, "%c Day Mode brightness: %i       ", (sel == 1 ? '>' : ' '), dayMode.brightness_level);
        } else {
            sprintf(fmtbuf, "%c Day Mode brightness: [System]", (sel == 1 ? '>' : ' '));
        }
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Day Mode LED brightness: %u%%  ", (sel == 2 ? '>' : ' '), dayMode.led_brightness);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Day Mode temperature: %uK ", (sel == 3 ? '>' : ' '), dayMode.screen_temperature * 100);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Day Mode start time: ", (sel == 4 ? '>' : ' '));
        Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf);
        // I aien't making it do math for the X coordinates, do it yourself
        Draw_DrawFormattedString(148, posY,
            timeEdit && sel == 4 && !minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(dayNightSettings.light_startmin / 60));
        Draw_DrawString(160, posY, COLOR_WHITE, ":");
        Draw_DrawFormattedString(166, posY,
            timeEdit && sel == 4 && minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(dayNightSettings.light_startmin % 60));
        posY += SPACING_Y;

        posY = Draw_DrawString(10, posY, COLOR_TITLE, "Night mode:") + SPACING_Y;

        if(nightMode.brightness_level > 0) {
            sprintf(fmtbuf, "%c Night Mode brightness: %i       ", (sel == 5 ? '>' : ' '), nightMode.brightness_level);
        } else {
            sprintf(fmtbuf, "%c Night Mode brightness: [System]", (sel == 5 ? '>' : ' '));
        }
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode LED brightness: %u%%  ", (sel == 6 ? '>' : ' '), nightMode.led_brightness);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode temperature: %uK ", (sel == 7 ? '>' : ' '), nightMode.screen_temperature * 100);
        posY = Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf) + SPACING_Y;

        sprintf(fmtbuf, "%c Night Mode start time: ", (sel == 8 ? '>' : ' '));
        Draw_DrawString(10, posY, COLOR_WHITE, fmtbuf);
        Draw_DrawFormattedString(160, posY,
            timeEdit && sel == 8 && !minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(dayNightSettings.night_startmin / 60));
        Draw_DrawString(172, posY, COLOR_WHITE, ":");
        Draw_DrawFormattedString(178, posY,
            timeEdit && sel == 8 && minuteSelected ? COLOR_ORANGE : COLOR_WHITE,
            "%02u", (unsigned)(dayNightSettings.night_startmin % 60));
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

        Draw_FlushFramebuffer();
        Draw_Unlock();
    }
    while (!menuShouldExit);

    Redshift_ApplyNightLightSettings(true);
}
