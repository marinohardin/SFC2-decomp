//	tEntity_MineBlast.h: tEntity_MineBlast, the entity of a mine's blast.
// Evidence:  class (original file unknown)

#ifndef tEntity_MineBlast_h
#define tEntity_MineBlast_h 1

#include "unsorted/tEntity.h"

class tFx_MineBlast;

// HYPOTHESIS: only the members the constructor, destructor and slot 11 use are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_MineBlast : public tEntity
{
public:
	tEntity_MineBlast();
	virtual ~tEntity_MineBlast();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	double field_0x88;	// HYPOTHESIS: the time of construction
	tFx_MineBlast *field_0x90;
	float field_0x94;
};

#endif // tEntity_MineBlast_h
