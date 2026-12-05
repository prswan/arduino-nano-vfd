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
#include "KenwoodKRV77RPinout.h"

//
// This is on a Universal VFD V1.00 driver board driven by 3 x A5818 32-bit driver ICs.
// * The display is fitted solder side up lay flat against the PCB.
// NOTE: this is a 0.156" pitch display installed on V1.
// * V1 pins 28,75,76 (A32,A93,A94) are cut on the V3 pad grid for FD and Fil.
//
// This is a long 214mm wide display comprising two separate displays:
// 1) Main display on the right (Grids 1GA to 9GA, Segments S1 to S20 and a to p. total 36 segments)
// 2) EQ display on the left (Grids 1GB to 8GB, Segments B1 to B13 and SCB)
//
// There are 66 driver pins total. For everything it needs all 3 drivers, however
// if S2 "[1 - 10]"" and S3 "[11 - 20]" are skipped, 64 driver pins would be possible with
// a lot of cross wiring. I didn't do that here and went with the simple 3 driver option.
//
// The service manual shows the following tied lines:
// - S5 & S19 ("DELAY" and Video Monitor "3")
// - S11 and o ("TUNED" and 7-seg -)
// I don't think there is any particular meaning, suspect just to fit in the available drive pins. 
//
// VFD Pin 49 "FD" appears to go to a metal bar between the two halves supporting the filament wires.
// In the service manual it's connected via 10K to +5V that translates to +Vbb on the Universal 
// VFD positive voltage drive board.
//
// See Universal VFD V1.00 Pinout.txt
//
// LSB=31, MSB=0 (physical pins 32 to 1). 31 is the first bit out and 0 the last bit out
//
// IC : Bit   31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16  8  9 10 11 12 13 14 15 0  1  2  3  4  5  6  7
//      Byte  |           0         |  |         1          |  |          2         | |          3         |
//
// Pin Layout
// -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VFD Func :  F   F       a   b   c 1GA 2GA   d   e   f   g   h   i   j   k   l   m   n   o   p 3GA 4GA  S1  S2  S3 5GA 6GA  S4  S5  S6 7GA 8GA  S7  S8  S9 S10  S11 S12 9GA S13 S14 S15 S16 S17 S18 S19     FD     S20  B1  B2  B3  B4  B5  B6  B7  B8  B9 B10 B11 B12 B13 1GB  2GB 3GB 4GB 5GB 6GB 7GB 8GB SCB      F   F
// -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VFD Pin  :  1   2       4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32  33  34  35  36  37  38  39  40  41  42  43  44  45  46  47      49      51  52  53  54  55  56  57  58  59  60  61  62  63  64  65  66  67  68  69  70  71  72  73      75  76
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// V1 Pin   : 76  75  74  73  72  71  70  69  68  67  66  65  64  63  62  61  60  59  58  57  56  55  54  53  52  51  50  49  48  47  46  45  44  43  42  41  40  39  38  37  36  35  34  33  32  31  30  29  28  27  26  25  24  23  22  21  20  19  18  17  16  15  14  13  12  11  10   9   8   7   6   5   4   3   2   1
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// A Func.  :  F   F      91  89  88  87  86  84  83  82  81  79  78  77  76  74  73  72  71  68  67  66  65  63  62  61  60  58  57  56  55  53  52  51  50  47  46  45  44  42  41  40  39  37  36  35              30  29  26  25  24  23  21  20  19  18  16  15  14  13  11  10   9   8   6   5   4   3   1       F   F
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// U3 OUT   :             19  20  12  21  11  10  23   9  24  25   7  26   6   5  28   4  29   2  31   1  32
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// U2 OUT   :                                                                                                 17  15  18  14  13  20  12  21  22  10  23   9  25   7  26   6   5  28   4  29  30   2  31
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// U1 OUT   :                                                                                                                                                                                                         15  18  13  20  12  21  22  10  23   9   8  25   7  26  27   5  28   4   3  30   2  31  32
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// Main display grid pin map
static const PinMap s_pinMapGrid[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    {64 + (21-1)}, // pin  7 - 1GA
    {64 + (11-1)}, // pin  8 - 2GA
    {64 + (31-1)}, // pin 22 - 3GA
    {64 + ( 1-1)}, // pin 23 - 4GA
    {32 + (18-1)}, // pin 27 - 5GA
    {32 + (14-1)}, // pin 28 - 6GA
    {32 + (21-1)}, // pin 32 - 7GA
    {32 + (22-1)}, // pin 33 - 8GA
    {32 + ( 6-1)} // pin 32 - 9GA
};

// Main display segment pin map 
static const PinMap s_pinMapSegment[] PROGMEM =
{
    {0}, // pinMap[0] is not used
    // bit (OUT-1)
    // 1st Logical Segment Group, S1 to S20
    {64 + (32-1)}, // pin 24 - S1
    {32 + (17-1)}, // pin 25 - S2
    {32 + (15-1)}, // pin 26 - S3
    {32 + (13-1)}, // pin 29 - S4
    {32 + (20-1)}, // pin 30 - S5
    {32 + (12-1)}, // pin 31 - S6
    {32 + (10-1)}, // pin 34 - S7
    {32 + (23-1)}, // pin 35 - S8
    {32 + ( 9-1)}, // pin 36 - S9
    {32 + (25-1)}, // pin 37 - S10
    {32 + ( 7-1)}, // pin 38 - S11
    {32 + (26-1)}, // pin 39 - S12
    {32 + ( 5-1)}, // pin 41 - S13
    {32 + (28-1)}, // pin 42 - S14
    {32 + ( 4-1)}, // pin 43 - S15
    {32 + (29-1)}, // pin 44 - S16
    {32 + (30-1)}, // pin 45 - S17
    {32 + ( 2-1)}, // pin 46 - S18
    {32 + (31-1)}, // pin 47 - S19
    {0 + (15-1)}, // pin 51 - S20
    // 2nd Logical Segment Letter Group S21+
    {64 + (19-1)}, // pin  4 - a - S21
    {64 + (20-1)}, // pin  5 - b - S22
    {64 + (12-1)}, // pin  6 - c - S23
    {64 + (10-1)}, // pin  9 - d - S24
    {64 + (23-1)}, // pin 10 - e - S25
    {64 + ( 9-1)}, // pin 11 - f - S26
    {64 + (24-1)}, // pin 12 - g - S27
    {64 + (25-1)}, // pin 13 - h - S28
    {64 + ( 7-1)}, // pin 14 - i - S29
    {64 + (26-1)}, // pin 15 - j - S30
    {64 + ( 6-1)}, // pin 16 - k - S31
    {64 + ( 5-1)}, // pin 17 - l - S32
    {64 + (28-1)}, // pin 18 - m - S33
    {64 + ( 4-1)}, // pin 19 - n - S34
    {64 + (29-1)}, // pin 20 - o - S35
    {64 + ( 2-1)} // pin 21 - p - S36
};

//
// The resulting registerMask for the main display.
// The driver IC chain is 96-bits or 12 bytes.
// The last 65-bits are used for the main display that are the first 65-bits shifted in.
//
static const UINT8 s_registerMask[] PROGMEM =
{
    0xFF,0xFF,0xFF,0xFF, 
    0xFF,0xFF,0xFF,0xFF, 
    0x00,0x00,0x40,0x00
};

void KenwoodKRV77RPinout::getProperties(
    PinoutProperties *pinoutProperties)
{
    memset(pinoutProperties, 0x00, sizeof(*pinoutProperties));

    pinoutProperties->driverType        = DriverTypeSN75518;
    pinoutProperties->spiClockFrequency = 2;
    pinoutProperties->registerLenInBits = 96;
    pinoutProperties->p_registerMask    = s_registerMask;
    pinoutProperties->numGrids          = ARRAYSIZE(s_pinMapGrid) - 1;
};

void KenwoodKRV77RPinout::getPinMapGrid(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapGrid;
    *numEntries = ARRAYSIZE(s_pinMapGrid);
};

void KenwoodKRV77RPinout::getPinMapSegment(
    const PinMap **p_pinMap,
    UINT8 *numEntries)
{
    *p_pinMap = s_pinMapSegment;
    *numEntries = ARRAYSIZE(s_pinMapSegment);
};
