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
#ifndef AHT10Driver_h
#define AHT10Driver_h

#include "Types.h"

//
// ASAIR AHT10 temperature & humidity sensor on the Nano I2C bus (A4 SDA, A5 SCL).
//
// Blocking, polled driver. Fixed point integer results avoid pulling in the
// AVR float library:
//   temperature in tenths of a degree Centigrade (e.g. 235 = 23.5C)
//   humidity    in tenths of a percent RH        (e.g. 456 = 45.6%RH)
//
class AHT10Driver
{
    public:

        // Trigger a measurement and wait for the result. Returns false if the
        // device NACKs, the bus hangs, or the device stays busy, with a total
        // timeout of s_timeoutMs.
        static bool read(
            INT16  *temperatureDeciC,
            UINT16 *humidityDeciPercent
        );

        static const UINT32 s_timeoutMs = 10000;

    private:

        static bool readStatus(
            UINT8 *status
        );

        static bool initialize(
            UINT32 startMs
        );
};

#endif
