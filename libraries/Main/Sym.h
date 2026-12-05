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
#ifndef Sym_h
#define Sym_h

//
// Symbol identification
//
typedef enum {

    SymNone = 0,

    // Sony TC-WR775
    SymText_DOLBY_NR,
    SymText_A_plus_B,
    SymText_B,
    SymText_C,
    SymMinus,
    SymText_MEMORY,
    SymDecimalPoint,
    SymText_HIGH,
    SymText_NORM,
    SymPlayReverse,
    SymPlayForward,
    SymTextBox_FADE,
    SymFadeArrowHeadForward,
    SymFadeArrowHeadReverse,
    SymText_PLAY,
    SymText_AUTO_PAUSE,
    SymPause,
    SymText_REC,
    SymText_BLANK_SKIP,
    SymDotBar123,
    SymDotBar4,

    // Sony DVP-NS725P Additions
    SymText_DVD,
    SymText_TRK,
    SymText_V,
    SymText_CD,
    SymRepeat,
    SymText_1,
    SymMovieCamera,
    SymColon,
    SymDolbyDoubleD_D,
    SymText_MP3,
    SymText_dts,

    // Panasonic DVD-RV32 Additions
    SymText_PGM,    
    SymText_A_minus,
    SymText_GROUP,  
    SymText_TITLE,  
    SymText_TRACK,  
    SymText_CHAP,   
    SymText_D_N_R,  
    SymText_PG,     
    SymText_D_MIX,  
    SymText_A_SRD,  
    SymText_BASS,   
    SymText_CINEMA, 
    SymText_D_ENH,  
    SymText_VIDEO,  
    SymText_RND,    
    SymText_AUDIO,  
    SymText_WMA,    
    SymText_VR,     

    // Samsung BD-P1590 Additions
    SymDiscIn,   
    SymText_BD,  
    SymText_USB, 
    SymText_HDMI,
    SymText_HD,  
    SymText_24F, 

    // Samsung BD-P1590 Graphic Symbol Additions, Group 0
    SymBarBottom,
    SymSquare,

    // Samsung BD-P1590 Graphic Symbol Additions, Group 1
    SymArrowHeadForwardLight,
    SymArrowHeadForward,
    SymArrowHeadForwardBold,
    SymChevron,
    SymText_8,

    // Pioneer DVR-220 Additions
    SymText_HDD,
    SymArrowHeadReverse,
    SymText_PL,
    SymText_PM,
    SymText_2,
    SymText_3,
    SymText_REM,
    SymText_P,
    SymText_R,
    SymText_W,
    SymClock,
    SymText_DISC,
    SymText_FINE,
    SymText_AUTO,
    SymText_SP,
    SymText_L,
    SymText_SAP,
    SymText_LP,
    SymArrowForward,
    SymText_CH,
    SymText_VPS,
    SymText_OVER,
    SymText_EP,
    SymArrowReverse,
    SymText_H,
    SymText_M,
    SymText_S,
    SymText_PDC,
    SymText_NTSC,
    SymText_MN,

    // TEAC PD-D1200 Additions
    SymText_EDIT,
    SymText_INTRO,
    SymText_SHUFFLE,
    SymText_MIN,
    SymText_SEC,
    SymText_TOTAL,
    SymText_PAUSE,
    SymText_EACH,
    SymText_REMAIN,
    SymText_REPEAT,
    SymText_ONE,
    SymText_ALL,

    // Koss WMS1100 Additions
    SymHeart,
    SymVerticalLine,
    SymArrowHeadDown,
    SymText_EQ,
    SymText_ROCK,
    SymArrowHeadUp,
    SymText_LOC,
    SymText_ST,
    SymText_CLAS,
    SymDoubleCircle,
    SymText_POP,
    SymText_LOUD,
    SymText_RPT,
    SymText_SCAN,
    SymText_Sub_dot_W,

    // Sony CDP-C305 Additions
    SymText_FADE,

    // Philips FC-40 Additions
    SymText_HX_PRO,
    SymText_DOLBY_B,
    SymText_DOLBY_C,
    SymText_MPX_F,
    SymText_NORMAL,
    SymText_CrO2,
    SymText_METAL,
    SymText_MEMO,
    SymText_dB,

    // Kenwood KR-V77R Main Display Additions
    SymText_EQ_REC,
    SymText_STEREO,
    SymText_FM,
    SymText_MHz,            
    SymText_VOLUME_LEVEL,
    SymText_REAR,
    SymText_DEFEAT,
    SymText_DELAY,
    SymText_ms,
    SymText_ON,
    SymText_TUNED,
    SymText_AM,
    SymText_KHz,
    SymText_MUTING,         
    SymText_AUDIO_INJECTION,
    SymText_BAL,
    SymText_TAPE_2,
    SymText_1_10,
    SymText_VIDEO_MONITOR,
    SymText_11_20,

    // Kenwood KR-V77R EQ Display Additions
    SymDotBar,
    SymText_SET,
    SymText_M_A,
    SymText_M_B,
    SymText_M_C,
    SymText_M_D,
    SymText_M_E,
    SymText_150,
    SymText_400,
    SymText_1K,
    SymText_2_4K,
    SymText_6K,

    // Panasonic SA-BT330 Additions
    SymText_RDS,
    SymText_SRD,

    // Toshiba HD-A2 Additions
    SymText_minus_A,
    SymText_ADV,
    SymText_SACD,
    SymText_2ch,
    SymFastForward,
    SymText_CHP,
    SymText_MULTI,
    SymText_RANDOM,
    SymFastReverse,
    SymText_480,
    SymText_i,
    SymText_p,
    SymText_576,
    SymText_720p,
    SymText_1080,

    // JVC XV-M565 Additions
    SymText_3D_PHONIC,
    SymText_PROGRAM,
    SymText_KEY,
    SymText_KARAOKE,
    SymText_RESUME,
    SymText_THEATER,
    SymText_V_MASK,
    SymText_V_REPLACE,
    SymText_VCD,

    // Kenwood RXD-F4 Additions
    SymText_PRESENCE,
    SymText_NB,
    SymText_A_B,
    SymBox,
    SymText_LLC,
    SymCircle,
    SymText_ECHO,
    SymText_SURROUND,
    SymText_OTE,
    SymText_3_STEREO,
    SymText_EQ_ON,
    SymText_SLEEP,
    SymLeftSemiCircle,
    SymContinuousPlay,
    SymRightSemiCircle,
    SymRecordDot,
    SymText_PROG,
    SymText_SINGLE,
    SymText_VOL,

    //
    SymEnd
} Sym;

#endif
