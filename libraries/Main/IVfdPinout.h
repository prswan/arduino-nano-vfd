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
#ifndef IVfdPinout_h
#define IVfdPinout_h

#include "Arduino.h"
#include "Types.h"


//
// Indication of the compatible drive type for this VFD pinout connection.
//
typedef enum 
{
    // Shift Registers
    DriverTypeSN75512,
    DriverTypeSN75518,
    DriverTypeUCN5818,

    // Integrated Bit Map
    DriverTypePT6315,
    DriverTypePT6311

} DriverType;

//
// Basic pinout & driver properties for the VFD.
// The registerMask is located in PROGMEM
//
typedef struct _PinoutProperties
{
    //
    // The specific type of the driver IC used to accomodate minor variations,
    // e.g. SPI clock freqency.
    //
    DriverType   driverType;

    //
    // SPI clock frequency in MHz.
    // Only 1,2 & 4 are supported using the Nano.
    //
    UINT8        spiClockFrequency;

    //
    // The number of bits in the driver IC shift register.
    //
    UINT8        registerLenInBits;

    //
    // Pointer to the driver IC register mask for this display
    // in PROGMEN bytes rounded up from registerLenInBits.
    //
    const UINT8 *p_registerMask;

    //
    // The number of grids for the bitmap scan, usually the same as the grid pin count.
    //
    UINT8        numGrids;

} PinoutProperties;

//
// This maps the display pin to the driver IC register bit.
//
// The array index is the grid (G1..Gx) or segment (S1..Sx) pin number,
// pinMap[0] is not used.
//
// bit - The driver IC register bit connected to the VFD pin
//       0..7, 0 - low, shift first, 7 - high, shift last.
//
// The physical VFD pin number is only noted in the pinout comments.
// It was never used by the code so isn't stored, to save Flash.
//
// The prototype VFD driver Verboard is 1 driver IC of 32-bits (4 bytes).
// The production VFD driver PCB is up to 3 chained driver IC's making 96-bits (12 bytes).
//
// There are two pin maps for each display:
//
// * The Grid pin map that also defines the (static) grid enable bits used in the grid scan
// * The Segment pin map
//
typedef struct _PinMap
{
    UINT8 bit;

} PinMap;

static_assert(sizeof(PinMap) == 1, "PinMap must use 1 byte");

//
// Interface for the data container class holding the characteristics of the VFD.
//
class IVfdPinout
{
public:

    //
    // Supplies various VFD pinout & associated driver properties.
    //
    virtual void getProperties(
        PinoutProperties *pinoutProperties) = 0;

    //
    // Returns the physical connection map for the grid pins G1 .. Gx
    // as bit positions in the scan bitmap.
    // pinMap[0] is not used, the map entries begin at pinMap[1].
    // The pinMap is located in PROGMEM.
    //
    virtual void getPinMapGrid(
        const PinMap **p_pinMap,
        UINT8 *numEntries) = 0;

    //
    // Returns the physical connection map for the segment pins S1 .. Sx
    // as bit positions in the scan bitmap.
    // pinMap[0] is not used, the map entries begin at pinMap[1].
    // The pinMap is located in PROGMEM.
    //
    virtual void getPinMapSegment(
        const PinMap **p_pinMap,
        UINT8 *numEntries) = 0;
};

#endif
