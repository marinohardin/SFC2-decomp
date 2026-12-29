//	tEntity_ADDBlast.h: tEntity_ADDBlast, an ADD blast entity.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntity_ADDBlast_h
#define tEntity_ADDBlast_h 1

#include "unsorted/tEntity.h"

class tFx_ADDBlast;
class tFx_MineBlast;

// HYPOTHESIS: the base is tEntity, or a class between them; only the members its matched
// functions need are declared.
class tEntity_ADDBlast : public tEntity
{
public:
	tEntity_ADDBlast();
	virtual ~tEntity_ADDBlast();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual float vfunction14();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction22(unsigned aIndex, void *aRecord);
	// The setters of field_0x9c and field_0xa0 (0x00420f2f and 0x00420f3c, claimed on
	// tAuctionItem); 0x00418430 passes each an entity ID.
	virtual void vfunction23(int param_1);
	virtual void vfunction24(int param_1);
	virtual void vfunction25(int param_1);

	double field_0x88;	// HYPOTHESIS: the time of construction
	tFx_ADDBlast *field_0x90;
	tFx_MineBlast *field_0x94;
	float field_0x98;	// HYPOTHESIS: a scale on the radius; slot 14 returns the product
	tID field_0x9c;	// HYPOTHESIS: the entity the blast damages, once
	tID field_0xa0;	// HYPOTHESIS: the entity that fired, passed as the damage's source
	int field_0xa4;	// HYPOTHESIS: a 4-byte value; slot 25 stores its argument here
};

typedef char tEntity_ADDBlast_size_is_0xa8[ sizeof( tEntity_ADDBlast ) == 0xa8 ? 1 : -1 ];

#endif	// tEntity_ADDBlast_h
