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
#ifndef I2CBus_h
#define I2CBus_h

#include "Types.h"

//
// Thin blocking (caller polled) wrapper around the built in Arduino Wire library
// using the Nano hardware TWI on A4 (SDA) and A5 (SCL).
//
// Every transfer is bounded by the Wire library transaction timeout so a hung
// bus (e.g. SDA/SCL held low) returns a failure rather than blocking forever.
//
class I2CBus
{
    public:

        // Initialize the bus as master. Safe to call more than once.
        static void begin(
            UINT32 timeoutUs
        );

        // Write length bytes to the 7-bit address. Returns false on NACK or timeout.
        static bool write(
            UINT8        address,
            const UINT8 *data,
            UINT8        length
        );

        // Read length bytes from the 7-bit address. Returns false on NACK or timeout.
        static bool read(
            UINT8  address,
            UINT8 *data,
            UINT8  length
        );

    private:

        static bool s_initialized;
};

#endif
