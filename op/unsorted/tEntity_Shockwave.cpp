//	tEntity_Shockwave.cpp: tEntity_Shockwave, a shockwave entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_Shockwave : public tEntity
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x00420ab0
int tEntity_Shockwave::vfunction18()
{
	return 5;
}
