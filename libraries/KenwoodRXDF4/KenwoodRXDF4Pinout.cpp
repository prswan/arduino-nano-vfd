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
#include "KenwoodRXDF4Pinout.h"

//
// The display is mounted with VFD pin 57 at 2mm PCB position 1, so:
// PCB position = 58 - VFD pin.
//
// Universal VFD V1.20 mapping:
// - PCB positions 4..35 map to U1 and register bits 0..31.
// - PCB positions 36..67 map to U2 and register bits 32..63.
//
// The service manual identifies S1..S40 on VFD pins 6..45 and G1..G8
// on VFD pins 46..53. VFD pins 1..5 and 54..57 are not driver outputs.
//
// There is approximately 80mm of glass space and 10+32 drivers left on
// this V1.20 PCB for another Top mounted VFD.
//

// Segment pin map
static const PinMap s_pinMapSegment[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {32 + (24-1)}, // pin  6 - S1
    {32 + ( 8-1)}, // pin  7 - S2
    {32 + (25-1)}, // pin  8 - S3
    {32 + ( 7-1)}, // pin  9 - S4
    {32 + (26-1)}, // pin 10 - S5
    {32 + ( 6-1)}, // pin 11 - S6
    {32 + (27-1)}, // pin 12 - S7
    {32 + ( 5-1)}, // pin 13 - S8
    {32 + (28-1)}, // pin 14 - S9
    {32 + ( 4-1)}, // pin 15 - S10
    {32 + (29-1)}, // pin 16 - S11
    {32 + ( 3-1)}, // pin 17 - S12
    {32 + (30-1)}, // pin 18 - S13
    {32 + ( 2-1)}, // pin 19 - S14
    {32 + (31-1)}, // pin 20 - S15
    {32 + ( 1-1)}, // pin 21 - S16
    {32 + (32-1)}, // pin 22 - S17
    {(16-1)}, // pin 23 - S18
    {(17-1)}, // pin 24 - S19
    {(15-1)}, // pin 25 - S20
    {(18-1)}, // pin 26 - S21
    {(14-1)}, // pin 27 - S22
    {(19-1)}, // pin 28 - S23
    {(13-1)}, // pin 29 - S24
    {(20-1)}, // pin 30 - S25
    {(12-1)}, // pin 31 - S26
    {(21-1)}, // pin 32 - S27
    {(11-1)}, // pin 33 - S28
    {(22-1)}, // pin 34 - S29
    {(10-1)}, // pin 35 - S30
    {(23-1)}, // pin 36 - S31
    {( 9-1)}, // pin 37 - S32
    {(24-1)}, // pin 38 - S33
    {( 8-1)}, // pin 39 - S34
    {(25-1)}, // pin 40 - S35
    {( 7-1)}, // pin 41 - S36
    {(26-1)}, // pin 42 - S37
    {( 6-1)}, // pin 43 - S38
    {(27-1)}, // pin 44 - S39
    {( 5-1)} // pin 45 - S40
};

static const PinMap s_pinMapGrid[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {(28-1)}, // pin 46 - G1
    {( 4-1)}, // pin 47 - G2
    {(29-1)}, // pin 48 - G3
    {( 3-1)}, // pin 49 - G4
    {(30-1)}, // pin 50 - G5
    {( 2-1)}, // pin 51 - G6
    {(31-1)}, // pin 52 - G7
    {( 1-1)} // pin 53 - G8
};

//
// The display uses outputs on U1 and U2 of the 64-bit serial chain.
// Mask byte order is most-significant register byte first.
//
static const UINT8 s_registerMask[] PROGMEM =
{
    0xFF,0x80,0x00,0xFF,
    0x7F,0xFF,0xFF,0xFF
};

void KenwoodRXDF4Pinout::getProperties(
    PinoutProperties *pinoutProperties)
{
    memset(pinoutProperties, 0x00, sizeof(*pinoutProperties));

    pinoutProperties->driverType        = DriverTypeSN75518;
    pinoutProperties->spiClockFrequency = 2;
    pinoutProperties->registerLenInBits = 64;
    pinoutProperties->p_registerMask    = s_registerMask;
    pinoutProperties->numGrids          = ARRAYSIZE(s_pinMapGrid) - 1;
};

void KenwoodRXDF4Pinout::getPinMapGrid(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapGrid;
    *numEntries = ARRAYSIZE(s_pinMapGrid);
};

void KenwoodRXDF4Pinout::getPinMapSegment(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapSegment;
    *numEntries = ARRAYSIZE(s_pinMapSegment);
};
