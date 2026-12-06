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

//
// Development configuration for Controller V1.00 Serial No.: CTR20260701
//

#include "Main.h"

#include "Controller.h"
#include "Char5x7Dot.h"
#include "Char7Seg.h"
#include "Char14Seg.h"

#include "KronosSystem55Pinout.h"
#include "KronosSystem55Layout.h"

#include "PanasonicSABT330Pinout.h"
#include "PanasonicSABT330Layout.h"

#include "ToshibaHDA2Pinout.h"
#include "ToshibaHDA2Layout.h"

#include "TeacPDD1200Pinout.h"
#include "TeacPDD1200Layout.h"

#include "JvcXVM565Pinout.h"
#include "JvcXVM565Layout.h"

#include "KenwoodRXDF4Pinout.h"
#include "KenwoodRXDF4Layout.h"

// Controller Digital pin mappings
#define CONTROLLER_PIN_NEXT   (2)
#define CONTROLLER_PIN_SELECT (3)

static Controller controller;

void setup() {
  // put your setup code here, to run once:

  controller.muxSpi = new MuxSpi(MSBFIRST);

  controller.timer = new Timer();

  controller.buttons = new Buttons(CONTROLLER_PIN_NEXT, 
                                   CONTROLLER_PIN_SELECT);

  controller.regionSubTypeMap[0].subChar = RegionSubTypeChar5x7Dot;
  controller.regionSubTypeMap[0].ichar = new Char5x7Dot();

  controller.regionSubTypeMap[1].subChar = RegionSubTypeChar14Seg;
  controller.regionSubTypeMap[1].ichar = new Char14Seg();

  controller.regionSubTypeMap[2].subChar = RegionSubTypeChar7Seg;
  controller.regionSubTypeMap[2].ichar = new Char7Seg();

  IVfdPinout *vfdPinout0 = new PanasonicSABT330Pinout();
  IVfdLayout *vfdLayout0 = new PanasonicSABT330Layout();

  IVfdPinout *vfdPinout1 = new ToshibaHDA2Pinout();
  IVfdLayout *vfdLayout1 = new ToshibaHDA2Layout();

  IVfdPinout *vfdPinout2 = new TeacPDD1200Pinout();
  IVfdLayout *vfdLayout2 = new TeacPDD1200Layout();

  IVfdPinout *vfdPinout3 = new JvcXVM565Pinout();
  IVfdLayout *vfdLayout3 = new JvcXVM565Layout();

  IVfdPinout *vfdPinout4 = new KronosSystem55Pinout();
  IVfdLayout *vfdLayout4 = new KronosSystem55Layout();

  IVfdPinout *vfdPinout5 = new KenwoodRXDF4Pinout();
  IVfdLayout *vfdLayout5 = new KenwoodRXDF4Layout();

  ShiftRegisterBitMap *bitMap0 = new ShiftRegisterBitMap(vfdPinout0, 
                                                         vfdPinout1);

  ShiftRegisterBitMap *bitMap1 = new ShiftRegisterBitMap(vfdPinout2, 
                                                         vfdPinout3);

  ShiftRegisterBitMap *bitMap2 = new ShiftRegisterBitMap(vfdPinout4,
                                                         NULL);

  ShiftRegisterBitMap *bitMap3 = new ShiftRegisterBitMap(vfdPinout5,
                                                         NULL);

  controller.vfd[0][0].layout  = vfdLayout0;
  controller.vfd[0][0].display = bitMap0->getDisplay(0);

  controller.vfd[0][1].layout  = vfdLayout1;
  controller.vfd[0][1].display = bitMap0->getDisplay(1);

  controller.vfd[1][0].layout  = vfdLayout2;
  controller.vfd[1][0].display = bitMap1->getDisplay(0);

  controller.vfd[1][1].layout  = vfdLayout3;
  controller.vfd[1][1].display = bitMap1->getDisplay(1);

  controller.vfd[2][0].layout  = vfdLayout4;
  controller.vfd[2][0].display = bitMap2->getDisplay(0);

  controller.vfd[3][0].layout  = vfdLayout5;
  controller.vfd[3][0].display = bitMap3->getDisplay(0);

  controller.isShiftRegister = true;

  // The order is changed frequently due to cable routing
  controller.sys.sr.bitMap[0] = bitMap3; // Port Address 0, PL1
  controller.sys.sr.bitMap[1] = bitMap0; // Port Address 1, PL2
  controller.sys.sr.bitMap[3] = bitMap1; // Port Address 3, PL4
  controller.sys.sr.bitMap[4] = bitMap2; // Port Address 4, PL5

  controller.sys.sr.scan = new ShiftRegisterScan(controller.muxSpi, 
                                                 &(controller.sys.sr.bitMap[0]), 
                                                 ARRAYSIZE(controller.sys.sr.bitMap));

  controller.appEngineVfd = &controller.vfd[0][0]; // 8 digit SA-BT330
  controller.appEngineRegionId = 0;

  controller.stdOutVfd = &controller.vfd[2][0]; // System 55 5x7
  controller.stdOutRegionId = 0;

  controller.uutVfd = &controller.vfd[0][1]; // HD-A2 UUT - this has failed, needs hardware investigate.
  controller.uutRegionId = 0;

  // 7 or 14-seg example
  // Info temperature, e.g. "25c"
  controller.temperature.vfd = &controller.vfd[3][0]; // RXD-F4 6-digit 14-seg
  controller.temperature.regionId = 0;
  controller.temperature.useDegreesCharacter = false;
  controller.temperature.wholeUnits = 2;
  controller.temperature.decimalUnits = 0;
  controller.temperature.decimalPointSymbol = SymNone;
  controller.temperature.decimalPointSymbolInstance = 0;
  controller.temperature.degreesSymbol = SymNone;
  controller.temperature.degreesSymbolInstance = 0;

  // Info humidity, e.g. "64rh"
  controller.humidity.vfd = &controller.vfd[3][0]; // RXD-F4 4 digit 7-seg
  controller.humidity.regionId = 1;
  controller.humidity.usePercentCharacter = false;
  controller.humidity.percentSymbol = SymNone;
  controller.humidity.percentSymbolInstance = 0;

/* 5x7 example
  // Info temperature
  controller.temperature.vfd = &controller.vfd[2][0]; // Kronos
  controller.temperature.regionId = 0;
  controller.temperature.useDegreesCharacter = true;
  controller.temperature.wholeUnits = 2;
  controller.temperature.decimalUnits = 1;
  controller.temperature.decimalPointSymbol = SymNone;
  controller.temperature.decimalPointSymbolInstance = 0;
  controller.temperature.degreesSymbol = SymNone;
  controller.temperature.degreesSymbolInstance = 0;

  // Info humidity
  controller.humidity.vfd = &controller.vfd[2][0]; // Kronos
  controller.humidity.regionId = 0;
  controller.humidity.usePercentCharacter = true;
  controller.humidity.percentSymbol = SymNone;
  controller.humidity.percentSymbolInstance = 0;
*/
  // Info spectrum analyzer on the RXD-F4 7 bar EQ, region 0.
  // Bands 63Hz to 6300Hz on bars 1 to 6, bar 7 unused.
  controller.spectrum.vfd = &controller.vfd[3][0]; // RXD-F4
  controller.spectrum.regionId = 0;
}

void loop() {
  // put your main code here, to run repeatedly:
  Main(&controller);
}
