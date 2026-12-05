#include "unsorted/tEntity.h"

// HYPOTHESIS: the effect object the entity keeps, taken to be tFx_MineBlast from the names, as
// tEntity_Corpses keeps a tFx_Corpses; only the slots up to the one called (offset 0x24) are
// declared.
class tFx_MineBlast
{
public:
	virtual ~tFx_MineBlast();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
};

// HYPOTHESIS: only the destructor and the effect pointer at 0x90 are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_MineBlast : public tEntity
{
public:
	virtual ~tEntity_MineBlast();

	char field_0x88[0x8];
	tFx_MineBlast *field_0x90;
};

// FUNCTION: STARFLEETOP 0x004211bf
// FUNCTION: STARFLEETOP 0x004211db
tEntity_MineBlast::~tEntity_MineBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}
