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
#ifndef Controller_h
#define Controller_h

#include "Types.h"
#include "IVfdPinout.h"
#include "IVfdLayout.h"
#include "MuxSpi.h"
#include "PT631xDriverIC.h"
#include "IDisplay.h"
#include "ShiftRegisterBitMap.h"
#include "ShiftRegisterScan.h"
#include "Timer.h"
#include "Buttons.h"
#include "VfdStdOut.h"

//
// There can be up to 16 displays visually arranged right to left and top to bottom
// on Controller Ports 1 through 8.
// Unused entries are NULL.
//
// Port 1: vfd[0][0], vfd[0][1]  => bitMap[0]
// Port 2: vfd[1][0], vfd[1][1]  => bitMap[1]
// ...
// Port 8: vfd[7][0], vfd[7][1]  => bitMap[7]
//
typedef struct _Controller
{
    MuxSpi*  muxSpi;
    Timer*   timer;
    Buttons* buttons;

    Vfd vfd[8][2];

    bool isShiftRegister;
    bool isDriverIC;

    union {

        // Universal PCB shift register based system.
        struct {

            ShiftRegisterBitMap* bitMap[8];
            ShiftRegisterScan*   scan;

        } sr;

        // Front Panel based integrated display system.
        struct {

            IDriverIC* idic[8];

        } dr;
    
    } sys;

    //
    // A small cheat to specify where to find a primary output.
    //
    // e.g. Vfd[port][display] in character region regionId. 
    //
    struct {

        UINT8 port;
        UINT8 display;
        UINT8 regionId;

    } primary;

    // 
    // VfdStdOut for the character implementations.
    //
    RegionSubTypeCharMap regionSubTypeMap[3];
    VfdStdOut* stdOut;

    // AppEngine menu description output.
    Vfd*   appEngineVfd;
    UINT8  appEngineRegionId;

    // StdOut for the Apps.
    Vfd*   stdOutVfd;
    UINT8  stdOutRegionId;

    // Unit Under Test VFD for bring-up and layout.
    Vfd*   uutVfd;
    UINT8  uutRegionId;

    //
    // Temperature info display characteristics
    // - vfd       - NULL == skip displaying temp.
    // - regionId  - Character region to use.
    //
    // - wholeUnits    - 2,3 (e.g. "25c" or " 25c").
    // - decimalUnits  - 0,1 (e.g. "25c", "25.1c")
    //
    // - useDegreesCharacter - true - if there is no Sym, use character 0xB0 & 'c', e.g. "°c"
    //                         Typically only supported on dot matrix displays
    //                         false - if there is no Sym, use "c" character alone, e.g. "25c"
    //
    // - decimalPointSymbol - SymNone     - add character "." (e.g. print "25.1c")
    //                        <symbol ID> - Light the symbol (e.g. print "251c")
    //                        Typically an instance of SymDecimalPoint
    // - decimalPointSymbolInstance - Instance number of the symbol to light.
    //
    // - degreesSymbol      - SymNone     - add character "c" (e.g. print "25c")
    //                        <symbol ID> - Light the symbol (e.g. Symbol::set & print "25")
    //                        Typically an instance of SymDegrees or SymDegreesC
    //                        Very few displays have a symbol, some oven ones do
    // - degreesSymbolInstance - Instance number of the symbol to light.
    //
    struct {
        Vfd*  vfd;
        UINT8 regionId;
        bool  useDegreesCharacter;
        UINT8 wholeUnits;
        UINT8 decimalUnits;
        Sym   decimalPointSymbol;
        UINT8 decimalPointSymbolInstance;
        Sym   degreesSymbol;
        UINT8 degreesSymbolInstance;

    } temperature;

    //
    // Humidity info display characteristics
    // - vfd       - NULL == skip displaying humidity.
    // - regionId  - Character region to use.
    //
    // - usePercentCharacter - true - if there is no Sym, use "%" character, e.g. "64%"
    //                         Typically only supported on dot matrix displays
    //                         false - if there is no Sym, use "rh" characters, e.g. "64rh"
    //
    // - percentSymbol      - SymNone     - add characters "%" or "rh" (e.g. print "64%" or "64rh")
    //                        <symbol ID> - Light the symbol (e.g. Symbol::set & print "64")
    //                        Typically an instance of SymPercent
    //                        Very few displays have a symbol, some oven ones do
    // - percentSymbolInstance - Instance number of the symbol to light.
    //
    // Temperature & humidity can share a display.
    // If temperature VFD & Region are the same as the humidity VFD & Region,
    // humidity is follows after temperature e.g. "25c 64rh"
    //
    struct {
        Vfd*  vfd;
        UINT8 regionId;
        bool  usePercentCharacter;
        Sym   percentSymbol;
        UINT8 percentSymbolInstance;

    } humidity;

    //
    // Spectrum analyzer info display characteristics.
    // When enabled (vfd != NULL) the INFO app reads the XR1091 inputs
    // rescales them to fit within the suplied bar lengths. 
    // If there aren't enough bar instances for all the bands they are 
    // skipped. Bands are displayed low band to high band. The refresh rate
    // is on every ::run call.
    //
    // - vfd       - NULL == skip displaying analyzer.
    // - regionId  - Bar region to use.
    //
    struct {
        Vfd*  vfd;
        UINT8 regionId;
    } spectrum;

} Controller;

#endif
