//	tVisSprite.h: name and base from the exe's RTTI, vftable 0x007b8314.

#ifndef tVisSprite_h
#define tVisSprite_h 1

#include "unsorted/tVisObject.h"

// No destructor is declared: 0x006870f0, which the deleting destructor 0x006870d0 calls, stores
// only tVisObject's vftable, as VC6's implicit one does.
class tVisSprite : public tVisObject
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which expands the constructor
	tVisSprite() : tVisObject( fn_kInlineTwin ) {}
	virtual ~tVisSprite();	// declared, so that no copy is made there
#endif
	// Slot 36, 0x00685af0: takes +0x48 from the asset and hands it to 0x006849d0.
	virtual void vfunction37( tAsset *asset );
	// HYPOTHESIS: slots 37 to 39 (0x005d6ef4 and twice 0x004bd431, shared bodies) are not declared.
};

#endif	// tVisSprite_h
