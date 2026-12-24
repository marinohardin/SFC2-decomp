//	tTestEntity.cpp: tTestEntity, a test entity.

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

// FUNCTION: STARFLEETOP 0x00422914
int tTestEntity::vfunction18()
{
	return 17;
}

// FUNCTION: STARFLEETOP 0x0042291d
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tTestEntity::scalar_deleting_destructor(unsigned char flags)
{
	this->fn_00422918();
	if (flags & 1)
		::operator delete(this);
	return this;
}
