//	tShuttleConversionEntry.h: what other units call on a row of the shuttle conversion panel.
// Evidence:  class (RTTI; original file unknown). The class itself is declared in
//            unsorted/tShuttleConversionEntry.cpp.

#ifndef tShuttleConversionEntry_h
#define tShuttleConversionEntry_h 1

class tShuttleConversionEntry;

// HYPOTHESIS: a member of tShuttleConversionEntry: it sets the byte at +0x104, which that class's
// constructor clears, and calls slot 4 of the object the constructor stores at +0xf4. No class is
// recorded for it, so it is declared free, taking the object in ecx.
void __fastcall fn_0048e1fa( tShuttleConversionEntry *entry );

#endif	// tShuttleConversionEntry_h
