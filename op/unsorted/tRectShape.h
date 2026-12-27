//	tRectShape.h: names and bases from the exe's RTTI, vftable 0x007a229c.

#ifndef tRectShape_h
#define tRectShape_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: the base RTTI puts between tRectShape and tVisObject; the exe holds no vftable for
// it, so nothing shows a member.
class tShape : public tVisObject
{
};

// No destructor is declared: 0x004c0067, which the deleting destructor 0x004c004b calls, stores
// only tVisObject's vftable, as VC6's implicit one does.
class tRectShape : public tShape
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, so that no copy is made there
	virtual ~tRectShape();
#endif
	// Slot 36, 0x00686fc0: takes +0x48 from the asset, and the rectangle at +0x34 from a bound asset.
	virtual void vfunction37( tAsset *asset );
	// HYPOTHESIS: slots 37 to 39 (0x005d6ef4 and twice 0x004bd431, shared bodies) are not declared.
};

#endif	// tRectShape_h
