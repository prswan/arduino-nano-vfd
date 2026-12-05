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
#include "SamsungBDP1590Pinout.h"


//
// VFD pin number to controller function/line address pin number (GR1 to GR12).
// Taken from the service manual, the grid pins are connected in order.
//
static const PinMap s_pinMapGrid[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (GR-1)
    {( 1-1)}, // pin  5 - G1
    {( 2-1)}, // pin  6 - G2
    {( 3-1)}, // pin  7 - G3
    {( 4-1)}, // pin  8 - G4
    {( 5-1)}, // pin  9 - G5
    {( 6-1)}, // pin 10 - G6
    {( 7-1)} // pin 11 - G7
};

//
// VFD pin number to controller function/line address pin number (SG1 to SG19).
// Taken from the service manual, the segment pins are NOT connected in order.
//
static const PinMap s_pinMapSegment[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {(19-1)}, // pin 16 - S1
    {(18-1)}, // pin 17 - S2
    {(17-1)}, // pin 18 - S3
    {(16-1)}, // pin 19 - S4
    {(15-1)}, // pin 20 - S5
    {(14-1)}, // pin 21 - S6
    {(13-1)}, // pin 22 - S7
    {(12-1)}, // pin 23 - S8
    {(11-1)}, // pin 24 - S9
    {(10-1)}, // pin 25 - S10
    {( 9-1)}, // pin 26 - S11
    {( 8-1)}, // pin 27 - S12
    {( 7-1)}, // pin 28 - S13
    {( 6-1)}, // pin 29 - S14
    {( 5-1)}, // pin 30 - S15
    {( 4-1)}, // pin 31 - S16
    {( 3-1)}, // pin 32 - S17
    {( 2-1)}, // pin 33 - S18
    {( 1-1)} // pin 34 - S19
};

//
// The resulting registerMask for this display.
// The driver IC operatees up to a 24-bit address.
// Only 20 bits are used for this display.
// configured for 20 bits, LS Byte and LS Bit first.
//
static const UINT8 s_registerMask[] PROGMEM =
{
    0xFF,0xFF,0xFF
};

void SamsungBDP1590Pinout::getProperties(
    PinoutProperties *pinoutProperties)
{
    memset(pinoutProperties, 0x00, sizeof(*pinoutProperties));

    // Used to select the flavour in the PT631xDriverIC implementation.
    pinoutProperties->driverType = DriverTypePT6315;

    pinoutProperties->p_registerMask = s_registerMask;

    // Used to calculate the driver IC memory address layout.
    pinoutProperties->registerLenInBits = 24;

    // This sets the driver IC grid configuration register.
    pinoutProperties->numGrids = ARRAYSIZE(s_pinMapGrid) - 1;
    pinoutProperties->spiClockFrequency = 2;
};

void SamsungBDP1590Pinout::getPinMapGrid(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapGrid;
    *numEntries = ARRAYSIZE(s_pinMapGrid);
};

void SamsungBDP1590Pinout::getPinMapSegment(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapSegment;
    *numEntries = ARRAYSIZE(s_pinMapSegment);
};
