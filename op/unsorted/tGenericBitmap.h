//	tGenericBitmap.h: tGenericBitmap, a visual object that adds no destructor of its own.
// Evidence:  class (RTTI: tGenericBitmap, vftable 0x007b7de0; original file unknown)

#ifndef tGenericBitmap_h
#define tGenericBitmap_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: 0x006877d0 is tGenericBitmap's implicit destructor: it is tVisObject's, expanded,
// and stores no vftable of tGenericBitmap. Only what its functions need is declared.
class tGenericBitmap : public tVisObject
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which expands the constructor
	tGenericBitmap() : tVisObject( fn_kInlineTwin ) {}
#endif
#ifdef TVISOBJECT_OUT_OF_LINE_DESTRUCTOR
	// MATCH-ONLY: declared for the unit that only calls it (0x006877d0), so that no copy is made there.
	virtual ~tGenericBitmap();
#endif
	// MATCH-ONLY: the name the deleting destructor (0x006877b0) calls the destructor by.
	void fn_006877d0()
	{
		this->tGenericBitmap::~tGenericBitmap();
	}
	tGenericBitmap *scalar_deleting_destructor( unsigned char flags );
};

#endif	// tGenericBitmap_h
