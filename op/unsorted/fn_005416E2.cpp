// Unit:      unsorted/fn_005416E2.cpp
// Functions: 0x005416e2 to 0x005417e9, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DynamicAllocator.h"
#include "unsorted/tTurn.h"

class tServCharacter;

// Specialized in unsorted/fn_00544000.cpp.
template<> tAllocatedClass* tClassAllocator<tServCharacter>::mAllocate();
template<> tClassAllocator<tServCharacter>::tClassAllocator();
extern "C" int atexit(void (*func)(void));

template<> tAllocatedClass* tClassAllocator<tTurn>::mAllocate();
template<> void tClassAllocator<tTurn>::mAssignAllocID( iAllocatorID allocID );

// FUNCTION: STARFLEETOP 0x005416e2
template<>
tClassAllocator<tTurn>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tTurn ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054171e
template<>
tAllocatedClass* tClassAllocator<tTurn>::mAllocate()
{
	tTurn* pClass = new tTurn();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00541767
template<>
void tClassAllocator<tTurn>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005417b1
void fn_005417b1()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005417bd
void fn_005417bd()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005417c9
void fn_005417c9()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the allocator of tServCharacter at 0x00c384c8; its name is not known.
// FUNCTION: STARFLEETOP 0x005417f5
// FUNCTION: STARFLEETOP 0x005417e9
// FUNCTION: STARFLEETOP 0x005417df
tClassAllocator<tServCharacter> g_00c384c8;
