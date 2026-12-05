//	tEntity_ADDBlast.cpp: tEntity_ADDBlast, an ADD blast entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ADDBlast : public tEntity
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x00420e46
int tEntity_ADDBlast::vfunction18()
{
	return 7;
}
