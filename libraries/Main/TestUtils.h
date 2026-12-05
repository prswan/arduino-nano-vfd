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
#ifndef TestUtils_h
#define TestUtils_h

#include "Controller.h"
#include "XR1091.h"

//
// Turn on all the segments
//
class SegOn
{
    public:

        static void onSelect(
            Controller* controller
        );
};

//
// Turn on all the pins, static drive, no scan
//
class PinOn
{
    public:

        static void onSelect(
            Controller* controller
        );
};

//
// Print out the manufacturer & model information
//
class Manufacturer
{
    public:

        // Prints the manufacturer string to StdOut
        static void onSelect(
            Controller* controller
        );

        // Prints the model string to StdOut
        static void onNextShortPress(
            Controller* controller
        );
};

//
// Print the scan Interrupt Service Routine run time overhead
//
class Performance
{
    public:

        static void onSelect(
            Controller* controller
        ) {};

        // Each press prints the ISR time is microseconds
        static void onNextShortPress(
            Controller* controller
        );
};

//
// Print the free heap memory
//
class Memory
{
    public:

        static void onSelect(
            Controller* controller
        ) {};

        // Each press prints the free memory
        static void onNextShortPress(
            Controller* controller
        );
};

//
// Print the ASCII character encoding
//
class TestAscii
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press increments to the next character
        static void onNextShortPress(
            Controller* controller
        );

    private:

        static UINT8 s_currentChar;
};

//
// Walk the symbol definitions
//
class TestSymbol
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press increments to the next character
        static void onNextShortPress(
            Controller* controller
        );

    private:

        static UINT8 s_groupIndex;
};

//
// Walk the bar encoding
//
class TestBar
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press increments to the next character
        static void onNextShortPress(
            Controller* controller
        );

        static void onNextLongPress(
            Controller* controller
        );

        static void run(
            Controller* controller
        );

    private:

        static UINT8 s_currentPosition;
        static bool  s_showScale;

        static bool  s_runBackground;
};

//
// Walk the number list encoding
//
typedef enum _TestNumberListPhase
{
    TestNumberListPhaseValue,
    TestNumberListPhaseHighlight,
    TestNumberListPhaseMarker

} TestNumberListPhase;

class TestNumberList
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press increments to the next value, then walks the
        // highlights & markers if the number list supports them.
        static void onNextShortPress(
            Controller* controller
        );

    private:

        static UINT8               s_currentNumber;
        static bool                s_displayAllTo;
        static TestNumberListPhase s_phase;
};

//
// Read the analog peak band-pass filter values
//
class TestEQ
{
    public:

        static void Run(
            Controller* controller
        );

        static void onSelect(
            Controller* controller
        );

        static void onDeSelect(
            Controller* controller
        );

        static void onNextShortPress(
            Controller* controller
        );

    private:

        static XR1091Band s_currentBand;
        static bool       s_runEnabled;
};

//
// Read the AHT10 I2C temperature & humidity sensor
//
class TestAHT10
{
    public:

        static void onSelect(
            Controller* controller
        );

        // Each press reads the sensor and prints "00C 00RH" or "FAIL"
        static void onNextShortPress(
            Controller* controller
        );
};

#endif
