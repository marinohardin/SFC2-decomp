//	tLanguageTag.h: the language tag keyed by the map of unsorted/fn_00721000.cpp.
// Evidence:  the pair destructor's symbol at 0x00720d40

#ifndef tLanguageTag_h
#define tLanguageTag_h 1

// HYPOTHESIS: only what the pair's symbol and its destructor need.
#include "Common/SmartPtr.h"

// The count, AddRef and Release are tRefCount's (0x00722050 calls its AddRef, the smart pointer's
// destructor 0x00729470 its Release, 0x00702da0).
class tLanguageTag : public tRefCount
{
public:
    enum eType { eType_0 };
};

// MATCH-ONLY: left out where a unit specializes the whole smart pointer (unsorted/fn_0071E990.cpp).
#ifndef TLANGUAGETAG_OWN_SMART_POINTER
// Defined in unsorted/fn_00722000.cpp.
template<> tSmartPtr<tLanguageTag>::tSmartPtr( const tSmartPtr<tLanguageTag>& copy );
#endif

#endif	// tLanguageTag_h
