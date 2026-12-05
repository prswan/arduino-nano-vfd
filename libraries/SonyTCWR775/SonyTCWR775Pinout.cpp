//
// Copyright (c) 2025, Paul R. Swan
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
#include "SonyTCWR775Pinout.h"

//
// This is the prototype Verboard build with single A5818 32-bit driver IC.
//
// IC1 - LSB=31, MSB=0 (physical pins 32 to 1). 31 is the first bit out and 0 the last bit out
//
// Pin Layout
// ------------------------------------------------------------------------------------------------------------
// VFD: ---  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 --- 27 28 29 30 31 32 33 34 35 36 37 39 39 40 41 42
// ------------------------------------------------------------------------------------------------------------
// IC1: Bit  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15     31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16
//      Byte |          3         |  |          2         |     |           0         |  |         1          |
//
//
static const PinMap s_pinMapGrid[] PROGMEM =
    {
        {0}, // pinMap[0] is not used
        // bit
        {7}, // pin 12 - G1
        {6}, // pin 11 - G2
        {5}, // pin 10 - G3
        {4}, // pin 9 - G4
        {3}, // pin 8 - G5
        {2}, // pin 7 - G6
        {1}, // pin 6 - G7
        {0} // pin 5 - G8
};

static const PinMap s_pinMapSegment[] PROGMEM =
    {
        {0}, // pinMap[0] is not used
        // bit
        {16}, // pin 42 - a - S1
        {17}, // pin 41 - b - S2
        {18}, // pin 40 - c - S3
        {19}, // pin 39 - d - S4
        {20}, // pin 38 - e - S5
        {21}, // pin 37 - f - S6
        {22}, // pin 36 - g - S7
        {23}, // pin 35 - h - S8
        {24}, // pin 34 - i - S9
        {25}, // pin 33 - j - S10
        {26}, // pin 32 - k - S11
        {27}, // pin 31 - l - S12
        {28}, // pin 30 - m - S13
        {12}, // pin 17 - n - S14
        {11}, // pin 16 - o - S15
        {10}, // pin 17 - p - S16
        {9}, // pin 14 - q - S17
        {8} // pin 13 - r - S18
};

//
// The resulting registerMask for this display.
// The driver IC chain is 32-bits or 4 bytes.
//
static const UINT8 s_registerMask[] PROGMEM =
{
    0xFF,0xFF,0xFF,0xFF
};

void SonyTCWR775Pinout::getProperties(
    PinoutProperties *pinoutProperties)
{
    memset(pinoutProperties, 0x00, sizeof(*pinoutProperties));

    pinoutProperties->driverType        = DriverTypeSN75518;
    pinoutProperties->spiClockFrequency = 2;
    pinoutProperties->registerLenInBits = 32;
    pinoutProperties->p_registerMask    = s_registerMask;
    pinoutProperties->numGrids          = ARRAYSIZE(s_pinMapGrid) - 1;
};

void SonyTCWR775Pinout::getPinMapGrid(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapGrid;
    *numEntries = ARRAYSIZE(s_pinMapGrid);
};

void SonyTCWR775Pinout::getPinMapSegment(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapSegment;
    *numEntries = ARRAYSIZE(s_pinMapSegment);
};
