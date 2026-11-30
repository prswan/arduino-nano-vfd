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
#include "I2CBus.h"

#include <Arduino.h>
#include <Wire.h>

// NOTE: Wire.setWireTimeout() requires AVR core 1.8.3 or later (1.8.6 in use).

bool I2CBus::s_initialized = false;

void I2CBus::begin(
    UINT32 timeoutUs
)
{
    if (!s_initialized)
    {
        Wire.begin();
        Wire.setClock(100000);
        s_initialized = true;
    }

    // The timeout is disabled by default in AVR core 1.8.6. Enable it and
    // reset the TWI hardware on timeout so the next transfer starts clean.
    Wire.setWireTimeout(timeoutUs, true);
    Wire.clearWireTimeoutFlag();
}

bool I2CBus::write(
    UINT8        address,
    const UINT8 *data,
    UINT8        length
)
{
    Wire.clearWireTimeoutFlag();

    Wire.beginTransmission(address);

    if (Wire.write(data, length) != length)
    {
        Wire.endTransmission();
        return false;
    }

    // 0 = success, 1 = too long, 2 = address NACK, 3 = data NACK, 4 = other, 5 = timeout
    UINT8 result = Wire.endTransmission();

    return (result == 0) && !Wire.getWireTimeoutFlag();
}

bool I2CBus::read(
    UINT8  address,
    UINT8 *data,
    UINT8  length
)
{
    Wire.clearWireTimeoutFlag();

    UINT8 received = Wire.requestFrom(address, length);

    if ((received != length) || Wire.getWireTimeoutFlag())
    {
        // Drain anything partially received
        while (Wire.available())
        {
            Wire.read();
        }

        return false;
    }

    for (UINT8 i = 0 ; i < length ; i++)
    {
        data[i] = (UINT8) Wire.read();
    }

    return true;
}
