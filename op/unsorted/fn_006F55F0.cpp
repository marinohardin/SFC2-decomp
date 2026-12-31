// Unit:      unsorted/fn_006F55F0.cpp
// Functions: 0x006f55f0 to 0x006f5640, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadState.h"
#include "unsorted/tGLSurfMgr.h"

// HYPOTHESIS: a pointer with a flag that says whether it is owned. mDone is the table's name for
// the empty body at 0x006c9980, which other empty functions share; the pointer's real type is not
// known.
class fn_006f55f0_object
{
public:
	void fn_006f55f0();

	bool field_0;
	tGLSurfMgr* field_4;
};

// FUNCTION: STARFLEETOP 0x006f55f0
void fn_006f55f0_object::fn_006f55f0()
{
	if( field_0 )
	{
		tGLSurfMgr* object = field_4;
		if( object != 0 )
		{
			object->tGLSurfMgr::mDone();
			operator delete( object );
		}
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f5630
void fn_006f5630()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: SetDefaultThreadObjectUse, called by address. Slot 1 of tThreadState's vftable
// (0x007bb20c) holds 0x006f5730, a body the original shares with tAllocatedClass::mSetAllocatorID,
// the name it is claimed under.
class fn_006f5730_object
{
public:
	void fn_006f5730( tThreadState::eUse defaultThreadObjectUse );
};

// FUNCTION: STARFLEETOP 0x006f5640
tThreadState::tThreadState( eUse defaultThreadObjectUse )
{
	reinterpret_cast< fn_006f5730_object* >( this )->fn_006f5730( defaultThreadObjectUse );
}
