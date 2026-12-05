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
#include "NumberList.h"


//
// Which of the pins for a number list entry to use.
//
typedef enum _NumberListPin
{
    NumberListPinValue,
    NumberListPinHighlight,
    NumberListPinMarker

} NumberListPin;


static const SegmentGroupNumberList* getNumberList(
    Vfd  *vfd,
    UINT8 regionId,
    UINT8 instance
)
{
    UINT8 numEntriesSegmentGroupNumberList;
    const SegmentGroupNumberList *p_segmentGroupNumberList;

    bool success = vfd->layout->getSegmentGroupNumberList(
        regionId,
        &p_segmentGroupNumberList,
        &numEntriesSegmentGroupNumberList);

    if (!success || (instance >= numEntriesSegmentGroupNumberList))
    {
        return NULL;
    }

    return &p_segmentGroupNumberList[instance];
}

static UINT8 readPinS(
    const NumberListEntry *p_entry,
    NumberListPin          which
)
{
    switch (which)
    {
        case NumberListPinHighlight:
            return pgm_read_byte_near(&p_entry->highlightPinS);
        case NumberListPinMarker:
            return pgm_read_byte_near(&p_entry->markerPinS);
        default:
            return pgm_read_byte_near(&p_entry->valuePinS);
    }
}

//
// Set all the "which" pins on grid pinG, for the entries from "first" onwards,
// with as few setSegments calls as possible.
// Values are set per number & displayTo. Highlights & markers are cleared.
//
static bool setGridPins(
    Vfd                   *vfd,
    const NumberListEntry *p_entries,
    UINT8                  numListLen,
    UINT8                  first,
    UINT8                  pinG,
    NumberListPin          which,
    bool                   displayTo,
    UINT8                  number
)
{
    SegmentState segState[NumberList::s_maxLength];
    UINT8 numSegs = 0;

    for (UINT8 i = first ; i < numListLen ; i++)
    {
        if (pgm_read_byte_near(&p_entries[i].pinG) != pinG)
        {
            continue;
        }

        UINT8 pinS = readPinS(&p_entries[i], which);

        if (pinS == 0)
        {
            continue;
        }

        // Entries are in number order, entries[0] is number 1.
        UINT8 value = i + 1;
        bool  on    = false;

        if ((which == NumberListPinValue) && (number > 0))
        {
            on = (value == number) || (displayTo && (value < number));
        }

        segState[numSegs].pinS = pinS;
        segState[numSegs].on   = on;
        numSegs++;

        // Flush if full, a list longer than s_maxLength all on one grid.
        if (numSegs == ARRAYSIZE(segState))
        {
            if (!vfd->display->setSegments(pinG, segState, numSegs))
            {
                return false;
            }

            numSegs = 0;
        }
    }

    if (numSegs == 0)
    {
        return true;
    }

    return vfd->display->setSegments(pinG, segState, numSegs);
}

//
// Common implementation of setHighlight & setMarker.
//
static bool setNumberPin(
    Vfd          *vfd,
    UINT8         regionId,
    UINT8         instance,
    UINT8         number,
    bool          on,
    NumberListPin which
)
{
    const SegmentGroupNumberList *p_seg = getNumberList(vfd, regionId, instance);

    if (p_seg == NULL)
    {
        return false;
    }

    bool supported = (which == NumberListPinHighlight) ?
                     (bool) pgm_read_byte_near(&p_seg->highlights) :
                     (bool) pgm_read_byte_near(&p_seg->markers);

    if (!supported)
    {
        return false;
    }

    // Out of range is ignored
    if ((number == 0) || (number > pgm_read_byte_near(&p_seg->numListLen)))
    {
        return true;
    }

    const NumberListEntry *p_entries = (const NumberListEntry *) pgm_read_ptr_near(&p_seg->entries);
    const NumberListEntry *p_entry   = &p_entries[number - 1];

    SegmentState segState;

    segState.pinS = readPinS(p_entry, which);
    segState.on   = on;

    if (segState.pinS == 0)
    {
        return true;
    }

    return vfd->display->setSegments(pgm_read_byte_near(&p_entry->pinG), &segState, 1);
}


bool NumberList::set(
    Vfd  *vfd,
    UINT8 regionId,
    UINT8 instance,
    bool  displayTo,
    UINT8 number
)
{
    const SegmentGroupNumberList *p_seg = getNumberList(vfd, regionId, instance);

    if (p_seg == NULL)
    {
        return false;
    }

    UINT8 numListLen = pgm_read_byte_near(&p_seg->numListLen);
    bool  highlights = (bool) pgm_read_byte_near(&p_seg->highlights);
    bool  markers    = (bool) pgm_read_byte_near(&p_seg->markers);

    const NumberListEntry *p_entries = (const NumberListEntry *) pgm_read_ptr_near(&p_seg->entries);

    bool success = true;

    // Update each grid once, at the first entry that uses it.
    for (UINT8 i = 0 ; i < numListLen ; i++)
    {
        UINT8 pinG = pgm_read_byte_near(&p_entries[i].pinG);
        bool  done = false;

        for (UINT8 j = 0 ; j < i ; j++)
        {
            if (pgm_read_byte_near(&p_entries[j].pinG) == pinG)
            {
                done = true;
                break;
            }
        }

        if (done)
        {
            continue;
        }

        success = setGridPins(vfd, p_entries, numListLen, i, pinG, NumberListPinValue, displayTo, number);

        // Clear all the highlights & markers
        if (success && highlights)
        {
            success = setGridPins(vfd, p_entries, numListLen, i, pinG, NumberListPinHighlight, false, 0);
        }

        if (success && markers)
        {
            success = setGridPins(vfd, p_entries, numListLen, i, pinG, NumberListPinMarker, false, 0);
        }

        if (!success)
        {
            return success;
        }
    }

    return success;
};

bool NumberList::setHighlight(
    Vfd  *vfd,
    UINT8 regionId,
    UINT8 instance,
    UINT8 number,
    bool  on
)
{
    return setNumberPin(vfd, regionId, instance, number, on, NumberListPinHighlight);
};

bool NumberList::setMarker(
    Vfd  *vfd,
    UINT8 regionId,
    UINT8 instance,
    UINT8 number,
    bool  on
)
{
    return setNumberPin(vfd, regionId, instance, number, on, NumberListPinMarker);
};
