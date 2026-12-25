//	tLanguageTag.h: the language tag keyed by the map of unsorted/fn_00721000.cpp.
// Evidence:  the pair destructor's symbol at 0x00720d40

#ifndef tLanguageTag_h
#define tLanguageTag_h 1

// HYPOTHESIS: only what the pair's symbol and its destructor need.
#include "Common/SmartPtr.h"

// The count and AddRef are tRefCount's (0x00722050 calls its AddRef).
class tLanguageTag : public tRefCount
{
public:
    enum eType { eType_0 };
    void Release();
};

// Defined in unsorted/fn_00722000.cpp.
template<> tSmartPtr<tLanguageTag>::tSmartPtr( const tSmartPtr<tLanguageTag>& copy );

#endif	// tLanguageTag_h
