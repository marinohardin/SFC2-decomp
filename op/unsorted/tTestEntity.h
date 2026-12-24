//	tTestEntity.h: tTestEntity, a test entity.
// Evidence:  class (RTTI: base tEntity, vftable 0x0079804c; original file unknown)

#ifndef tTestEntity_h
#define tTestEntity_h 1

#include "unsorted/tEntity.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tTestEntity : public tEntity
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	// HYPOTHESIS: 0x00422918, the destructor's thunk.
	void fn_00422918();
	void* scalar_deleting_destructor(unsigned char flags);
};

#endif	// tTestEntity_h
