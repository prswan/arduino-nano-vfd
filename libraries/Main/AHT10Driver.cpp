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
#include "AHT10Driver.h"
#include "I2CBus.h"

#include <Arduino.h>

// Datasheet section 5.3 - 7-bit address with ADR pin grounded
static const UINT8 s_address = 0x38;

// Datasheet Table 10 status bits
static const UINT8 s_statusBusy = 0x80;
static const UINT8 s_statusCal  = 0x08;

// Datasheet Table 9 commands (with the customary parameter bytes)
static const UINT8 s_cmdInitialize[] = {0xE1, 0x08, 0x00};
static const UINT8 s_cmdMeasure[]    = {0xAC, 0x33, 0x00};

// Datasheet timings
static const UINT16 s_powerOnMs      = 20;  // 5.1 power up to idle
static const UINT16 s_initializeMs   = 10;
static const UINT16 s_measureMs      = 80;  // 5.3 "over 75ms"
static const UINT16 s_busyPollMs     = 10;

static bool timedOut(
    UINT32 startMs
)
{
    return (millis() - startMs) >= AHT10Driver::s_timeoutMs;
}

bool AHT10Driver::readStatus(
    UINT8 *status
)
{
    return I2CBus::read(s_address, status, 1);
}

bool AHT10Driver::initialize(
    UINT32 startMs
)
{
    UINT8 status;

    // Allow the sensor to reach idle if we're very soon after power on
    if (millis() < s_powerOnMs)
    {
        delay(s_powerOnMs);
    }

    if (!readStatus(&status))
    {
        return false;
    }

    if (status & s_statusCal)
    {
        return true;
    }

    if (!I2CBus::write(s_address, s_cmdInitialize, sizeof(s_cmdInitialize)))
    {
        return false;
    }

    // Wait for the calibration load to complete
    do
    {
        delay(s_initializeMs);

        if (!readStatus(&status))
        {
            return false;
        }
    }
    while ((status & s_statusBusy) && !timedOut(startMs));

    return (status & s_statusCal) != 0;
}

bool AHT10Driver::read(
    INT16  *temperatureDeciC,
    UINT16 *humidityDeciPercent
)
{
    UINT32 startMs = millis();
    UINT8  data[6];

    // Each individual I2C transaction is also bounded by the same timeout
    // so a hung bus can't block longer than this.
    I2CBus::begin(s_timeoutMs * 1000UL);

    if (!initialize(startMs))
    {
        return false;
    }

    if (!I2CBus::write(s_address, s_cmdMeasure, sizeof(s_cmdMeasure)))
    {
        return false;
    }

    delay(s_measureMs);

    // Poll until the busy bit clears
    for (;;)
    {
        if (!I2CBus::read(s_address, data, sizeof(data)))
        {
            return false;
        }

        if (!(data[0] & s_statusBusy))
        {
            break;
        }

        if (timedOut(startMs))
        {
            return false;
        }

        delay(s_busyPollMs);
    }

    // 20-bit humidity then 20-bit temperature, sharing the nibbles in data[3]
    UINT32 rawHumidity    = ((UINT32) data[1] << 12) |
                            ((UINT32) data[2] <<  4) |
                            ((UINT32) data[3] >>  4);

    UINT32 rawTemperature = ((UINT32) (data[3] & 0x0F) << 16) |
                            ((UINT32) data[4] <<  8) |
                            ((UINT32) data[5]);

    // Datasheet 6.1: RH = (S / 2^20) * 100, in tenths with rounding.
    // Max 2^20 * 1000 fits comfortably in 32 bits.
    *humidityDeciPercent = (UINT16) (((rawHumidity * 1000UL) + (1UL << 19)) >> 20);

    // Datasheet 6.2: T = (S / 2^20) * 200 - 50, in tenths with rounding.
    // Max 2^20 * 2000 = 2,097,152,000 fits in an unsigned 32 bits.
    *temperatureDeciC = (INT16) ((INT32) (((rawTemperature * 2000UL) + (1UL << 19)) >> 20) - 500);

    return true;
}
