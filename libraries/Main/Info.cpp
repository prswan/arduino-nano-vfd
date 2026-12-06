//
// Copyright (c) 2026, Paul R. Swan
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without modification,
// are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS
// OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
// COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
// EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
// HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
// TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
// EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
#include "Info.h"
#include "AHT10Driver.h"
#include "Symbol.h"
#include "Bar.h"
#include "XR1091.h"

#include <Arduino.h>

// Sensor read interval
static const UINT32 s_updatePeriodMs = 10000;

bool   Info::s_runBackground;
bool   Info::s_updateNow;
UINT32 Info::s_lastUpdateMs;

// Round tenths to the nearest whole number, symmetric about zero
static INT16 roundDeci(
    INT16 deci
)
{
    return (deci >= 0) ? ((deci + 5) / 10) : ((deci - 5) / 10);
}

static void appendChar(
    char  *buffer,
    UINT8  size,
    char   c
)
{
    UINT8 len = strlen(buffer);

    if (len + 1 < size)
    {
        buffer[len]     = c;
        buffer[len + 1] = 0;
    }
}

//
// e.g. "25c", " 25c", "25.1c", "251c" (decimal point symbol), "25" (degrees symbol)
// or "--c" etc. on failure.
//
static void formatTemperature(
    Controller *controller,
    bool        valid,
    INT16       deciC,
    char       *buffer,
    UINT8       size
)
{
    UINT8 wholeUnits   = controller->temperature.wholeUnits;
    UINT8 decimalUnits = controller->temperature.decimalUnits;
    char  whole[8];
    char  tenth = '-';

    if (!valid)
    {
        strcpy(whole, "--");
    }
    else if (decimalUnits == 0)
    {
        snprintf(whole, sizeof(whole), "%d", roundDeci(deciC));
    }
    else
    {
        bool   negative = (deciC < 0);
        UINT16 absDeciC = negative ? (UINT16) -deciC : (UINT16) deciC;

        snprintf(whole, sizeof(whole), "%s%u", (negative ? "-" : ""), absDeciC / 10);
        tenth = '0' + (absDeciC % 10);
    }

    // Right justify to wholeUnits. NOTE: avr-libc printf doesn't support
    // the "%*s" variable width form (it aborts the output) so pad manually.
    buffer[0] = 0;

    for (UINT8 pad = strlen(whole) ; pad < wholeUnits ; pad++)
    {
        appendChar(buffer, size, ' ');
    }

    for (UINT8 i = 0 ; whole[i] != 0 ; i++)
    {
        appendChar(buffer, size, whole[i]);
    }

    if (decimalUnits > 0)
    {
        if (controller->temperature.decimalPointSymbol == SymNone)
        {
            appendChar(buffer, size, '.');
        }

        appendChar(buffer, size, tenth);
    }

    if (controller->temperature.degreesSymbol == SymNone)
    {
        if (controller->temperature.useDegreesCharacter)
        {
            appendChar(buffer, size, (char) 0xB0);
        }

        appendChar(buffer, size, 'c');
    }
}

//
// e.g. "64rh", "64%", "64" (percent symbol) or "--rh" etc. on failure.
// Clamped to 2 digits.
//
static void formatHumidity(
    Controller *controller,
    bool        valid,
    UINT16      deciPercent,
    char       *buffer,
    UINT8       size
)
{
    if (!valid)
    {
        snprintf(buffer, size, "--");
    }
    else
    {
        UINT16 percent = (deciPercent + 5) / 10;

        if (percent > 99)
        {
            percent = 99;
        }

        snprintf(buffer, size, "%2u", percent);
    }

    if (controller->humidity.percentSymbol == SymNone)
    {
        if (controller->humidity.usePercentCharacter)
        {
            appendChar(buffer, size, '%');
        }
        else
        {
            appendChar(buffer, size, 'r');
            appendChar(buffer, size, 'h');
        }
    }
}

void Info::onSelect(
    Controller* controller
)
{
    (void) controller;
};

void Info::onNextShortPress(
    Controller* controller
)
{
    s_runBackground = !s_runBackground;

    if (s_runBackground)
    {
        // Symbols aren't affected by character printing so only set once
        setSymbols(controller, true);
        s_updateNow = true;
    }
    else
    {
        setSymbols(controller, false);
        clear(controller);
    }

    controller->stdOut->printf("\f%s", (s_runBackground ? "BACKGROUND" : "OFF"));
};

void Info::run(
    Controller* controller
)
{
    if (!s_runBackground)
    {
        return;
    }

    // The spectrum refreshes on every run
    updateSpectrum(controller);

    UINT32 nowMs = millis();

    if (!s_updateNow && ((nowMs - s_lastUpdateMs) < s_updatePeriodMs))
    {
        return;
    }

    s_updateNow    = false;
    s_lastUpdateMs = nowMs;

    update(controller);
};

void Info::setSymbols(
    Controller* controller,
    bool        on
)
{
    if (controller->temperature.vfd != NULL)
    {
        if ((controller->temperature.decimalUnits > 0) &&
            (controller->temperature.decimalPointSymbol != SymNone))
        {
            Symbol::set(controller->temperature.vfd,
                        controller->temperature.decimalPointSymbolInstance,
                        controller->temperature.decimalPointSymbol,
                        on);
        }

        if (controller->temperature.degreesSymbol != SymNone)
        {
            Symbol::set(controller->temperature.vfd,
                        controller->temperature.degreesSymbolInstance,
                        controller->temperature.degreesSymbol,
                        on);
        }
    }

    if ((controller->humidity.vfd != NULL) &&
        (controller->humidity.percentSymbol != SymNone))
    {
        Symbol::set(controller->humidity.vfd,
                    controller->humidity.percentSymbolInstance,
                    controller->humidity.percentSymbol,
                    on);
    }
};

void Info::clear(
    Controller* controller
)
{
    if (controller->temperature.vfd != NULL)
    {
        controller->stdOut->print(controller->temperature.vfd,
                                  controller->temperature.regionId,
                                  (const UINT8 *) "\f");
    }

    if (controller->humidity.vfd != NULL)
    {
        controller->stdOut->print(controller->humidity.vfd,
                                  controller->humidity.regionId,
                                  (const UINT8 *) "\f");
    }

    if (controller->spectrum.vfd != NULL)
    {
        UINT8 numInstances;
        bool  scale;
        UINT8 len;

        if (Bar::getProperties(controller->spectrum.vfd,
                               controller->spectrum.regionId,
                               &numInstances,
                               &scale,
                               &len))
        {
            for (UINT8 i = 0 ; i < numInstances ; i++)
            {
                Bar::set(controller->spectrum.vfd, controller->spectrum.regionId, i, false, 0);
            }
        }
    }
};

//
// Bands are shown low to high on bar instances 0 upwards. If there are
// fewer bars than bands the highest bands are dropped. Any bars beyond
// the bands are kept off.
//
// Readings are scaled linearly from the full 0-1023 ADC range to the bar
// length. A scale on segment 1 is kept off and the level uses the rest.
//
void Info::updateSpectrum(
    Controller* controller
)
{
    Vfd*  vfd      = controller->spectrum.vfd;
    UINT8 regionId = controller->spectrum.regionId;

    if (vfd == NULL)
    {
        return;
    }

    UINT8 numInstances;
    bool  scale;
    UINT8 len;

    if (!Bar::getProperties(vfd, regionId, &numInstances, &scale, &len))
    {
        return;
    }

    // Bar::set skips segment 1 when the scale is off, leaving len - 1 for the level.
    UINT8 levelLen = (scale && (len > 0)) ? (len - 1) : len;

    for (UINT8 i = 0 ; i < numInstances ; i++)
    {
        UINT8 level = 0;

        if (i < XR1091BandCount)
        {
            // The XR1091Band enum runs high (6300Hz) to low (63Hz).
            XR1091Band band  = (XR1091Band) (XR1091BandCount - 1 - i);
            UINT16     value = XR1091::Read(band);

            level = (UINT8) (((UINT32) value * levelLen) / 1023);
        }

        Bar::set(vfd, regionId, i, false, level);
    }
};

void Info::update(
    Controller* controller
)
{
    Vfd *tempVfd = controller->temperature.vfd;
    Vfd *humVfd  = controller->humidity.vfd;

    if ((tempVfd == NULL) && (humVfd == NULL))
    {
        return;
    }

    INT16  deciC       = 0;
    UINT16 deciPercent = 0;

    // Blocks for ~80ms normally, up to AHT10Driver::s_timeoutMs on a fault.
    bool valid = AHT10Driver::read(&deciC, &deciPercent);

    char tempText[12] = "";
    char humText[8]   = "";

    if (tempVfd != NULL)
    {
        formatTemperature(controller, valid, deciC, tempText, sizeof(tempText));
    }

    if (humVfd != NULL)
    {
        formatHumidity(controller, valid, deciPercent, humText, sizeof(humText));
    }

    // Each print starts with CR so it always starts at column 0.
    char line[24];

    if ((tempVfd == humVfd) &&
        (controller->temperature.regionId == controller->humidity.regionId))
    {
        // Shared display, e.g. "25c 64rh"
        snprintf(line, sizeof(line), "\r%s %s", tempText, humText);
        controller->stdOut->print(tempVfd, controller->temperature.regionId, (const UINT8 *) line);
        return;
    }

    if (tempVfd != NULL)
    {
        snprintf(line, sizeof(line), "\r%s", tempText);
        controller->stdOut->print(tempVfd, controller->temperature.regionId, (const UINT8 *) line);
    }

    if (humVfd != NULL)
    {
        snprintf(line, sizeof(line), "\r%s", humText);
        controller->stdOut->print(humVfd, controller->humidity.regionId, (const UINT8 *) line);
    }
};
