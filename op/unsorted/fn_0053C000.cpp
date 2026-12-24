// Unit:      unsorted/fn_0053C000.cpp
// Functions: 0x0053c136 to 0x0053c5b7, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DynamicAllocator.h"

extern "C" int atexit(void (*func)(void));

struct fn_00572ac3_elem;

// FUNCTION: STARFLEETOP 0x0053c136
template<>
tClassAllocator<tPoliticalTensionMatrix>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tPoliticalTensionMatrix ), this );
}

// HYPOTHESIS: the library's _Construct for the element of unsorted/fn_00572000.cpp; the copy
// constructor it calls makes that element a tPoliticalTensionVector.
// FUNCTION: STARFLEETOP 0x0053c357
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src )
{
	new ( (void*)dst ) tPoliticalTensionMatrix::tPoliticalTensionVector(
		*(const tPoliticalTensionMatrix::tPoliticalTensionVector*)&src );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c593
void fn_0053c593()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c59f
void fn_0053c59f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c5ab
void fn_0053c5ab()
{
	atexit(fn_004bd431);
}
