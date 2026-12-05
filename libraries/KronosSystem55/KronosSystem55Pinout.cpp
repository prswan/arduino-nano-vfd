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
#include "KronosSystem55Pinout.h"

//
// This is a complete front panel PCB originaly wired as a 5 bit wide data bus with the
// following modifications:
// - Since we're using 1-bit SPI, the board was patched to connect SERIAL OUT to DATA IN
//   from U1 to U5 creating a single 60-bit serial chain.
// - Diodes CR1 to CR7 were removed and CR1 to CR3 were replaced with a 0R link.
// - We also needed the built in latch that wasn't used on this PCB but thankfully common
//   to a pullup. This net was patched to the unused "key" IDC pin pad for ease of wiring.
//

//
// There is no public manual for this so the pin-to-driver mapping is 1-to-1 
// and also in character order
//
static const PinMap s_pinMapGrid[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {(16-1)}, // pin 16 - G1
    {( 4-1)}, // pin  4 - G2
    {(40-1)}, // pin 40 - G3
    {(52-1)}, // pin 52 - G4
    {(15-1)}, // pin 15 - G5
    {( 3-1)}, // pin  3 - G6
    {(39-1)}, // pin 39 - G7
    {(51-1)}, // pin 51 - G8
    {(14-1)}, // pin 14 - G9
    {( 2-1)}, // pin  2 - G10
    {(38-1)}, // pin 38 - G11
    {(50-1)}, // pin 50 - G12
    {(13-1)}, // pin 13 - G13
    {( 1-1)}, // pin  1 - G14
    {(37-1)}, // pin 37 - G15
    {(49-1)} // pin 49 - G16
};

//
// 5x7 only, 35 pins.
//
// There is no public manual for this so the pin-to-driver mapping is 1-to-1 
// and also in 5x7 character font byte & bit order
//
// Top    Left  is Column 1 Row 1
// Bottom Left  is Column 1 Row 7
// Top    Right is Column 5 Row 1
// Bottom Left  is Column 5 Row 7
//
static const PinMap s_pinMapSegment[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {(35-1)}, // pin 35 - S1  - C1 R1
    {(34-1)}, // pin 34 - S2  - C1 R2
    {(33-1)}, // pin 33 - S3  - C1 R3
    {(32-1)}, // pin 32 - S4  - C1 R4
    {(31-1)}, // pin 31 - S5  - C1 R5
    {(30-1)}, // pin 30 - S6  - C1 R6
    {(29-1)}, // pin 29 - S7  - C1 R7

    {(23-1)}, // pin 23 - S8  - C2 R1
    {(22-1)}, // pin 22 - S9  - C2 R2
    {(21-1)}, // pin 21 - S10 - C2 R3
    {(20-1)}, // pin 20 - S11 - C2 R4
    {(19-1)}, // pin 19 - S12 - C2 R5
    {(18-1)}, // pin 18 - S13 - C2 R6
    {(17-1)}, // pin 17 - S14 - C2 R7

    {(11-1)}, // pin 11 - S15 - C3 R1
    {(10-1)}, // pin 10 - S16 - C3 R2
    {( 9-1)}, // pin  9 - S17 - C3 R3
    {( 8-1)}, // pin  8 - S18 - C3 R4
    {( 7-1)}, // pin  7 - S19 - C3 R5
    {( 6-1)}, // pin  6 - S20 - C3 R6
    {( 5-1)}, // pin  5 - S21 - C3 R7

    {(47-1)}, // pin 47 - S22 - C4 R1
    {(46-1)}, // pin 46 - S23 - C4 R2
    {(45-1)}, // pin 45 - S24 - C4 R3
    {(44-1)}, // pin 44 - S25 - C4 R4
    {(43-1)}, // pin 43 - S26 - C4 R5
    {(42-1)}, // pin 42 - S27 - C4 R6
    {(41-1)}, // pin 41 - S28 - C4 R7

    {(59-1)}, // pin 59 - S29 - C5 R1
    {(58-1)}, // pin 58 - S30 - C5 R2
    {(57-1)}, // pin 57 - S31 - C5 R3
    {(56-1)}, // pin 56 - S32 - C5 R4
    {(55-1)}, // pin 55 - S33 - C5 R5
    {(54-1)}, // pin 54 - S34 - C5 R6
    {(53-1)} // pin 53 - S35 - C5 R7
};

//
// The resulting registerMask for this display.
// The driver IC chain is 5 x 12-bits or 60 bits total.
// This system requires 8-bit alignment so rounded up to 64-bits
// - The first 4 bits in fall off the end of the shift.
//
static const UINT8 s_registerMask[] PROGMEM =
{
    0x0F,0xFF,0xFF,0xFF, 0xFF,0xFF,0xFF,0xFF
};

void KronosSystem55Pinout::getProperties(
    PinoutProperties *pinoutProperties)
{
    memset(pinoutProperties, 0x00, sizeof(*pinoutProperties));

    pinoutProperties->driverType        = DriverTypeSN75512;
    pinoutProperties->spiClockFrequency = 1;
    pinoutProperties->registerLenInBits = 64;
    pinoutProperties->p_registerMask    = s_registerMask;
    pinoutProperties->numGrids          = ARRAYSIZE(s_pinMapGrid) - 1;
};

void KronosSystem55Pinout::getPinMapGrid(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapGrid;
    *numEntries = ARRAYSIZE(s_pinMapGrid);
};

void KronosSystem55Pinout::getPinMapSegment(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapSegment;
    *numEntries = ARRAYSIZE(s_pinMapSegment);
};
