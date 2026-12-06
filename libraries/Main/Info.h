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
#ifndef Info_h
#define Info_h

#include "Controller.h"

//
// Background information display, currently:
// - AHT10 temperature & humidity shown as configured by Controller::temperature
//   and Controller::humidity, refreshed every 10s.
// - XR1091 spectrum analyzer shown as configured by Controller::spectrum,
//   refreshed on every run.
//
class Info
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press toggles the background run on or off
        static void onNextShortPress(
            Controller* controller
        );

        static void run(
            Controller* controller
        );

    private:

        // Turn on or off the configured unit & decimal point symbols
        static void setSymbols(
            Controller* controller,
            bool        on
        );

        // Blank the configured temperature, humidity & spectrum regions
        static void clear(
            Controller* controller
        );

        // Read the sensor and print the result (or dashes on failure)
        static void update(
            Controller* controller
        );

        // Read the XR1091 bands and display them as bars
        static void updateSpectrum(
            Controller* controller
        );

        static bool   s_runBackground;
        static bool   s_updateNow;
        static UINT32 s_lastUpdateMs;
};

#endif
