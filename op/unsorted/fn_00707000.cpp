// Unit:      unsorted/fn_00707000.cpp
// Functions: 0x00707230 to 0x00707e60, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_00571ade_pair.h"
#define fn_007073a0_OPAQUE_INDEX	// MATCH-ONLY: the pair specialized below must not be instantiated yet
#include "Common/Database/Database.h"
#include <ios>

namespace nDatabase { class tID; }

// The storage's index value, whose destructor is 0x0070ca70.
// MATCH-ONLY: specialized so that it can carry the deleting destructor below, with the
// destructor left out of line.
namespace std
{
	template<> struct pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>
	{
		~pair();
		void* fn_007073a0(unsigned char flags);
	};
}

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// HYPOTHESIS: 0x00707370 is this destructor with ~tCallback inlined into it, the first store
// dropped; the deleting destructor calls it.
// FUNCTION: STARFLEETOP 0x00707350
// FUNCTION: STARFLEETOP 0x00707370
template<>
inline tMemberCallback<nDatabase::tDatabase, unsigned long>::~tMemberCallback()
{}

// MATCH-ONLY: nothing claimed here constructs one, so an explicit instantiation emits the
// vtable and the deleting destructor.
template class tMemberCallback<nDatabase::tDatabase, unsigned long>;

// FUNCTION: STARFLEETOP 0x00707380
void* fn_00571ade_pair::fn_00707380(unsigned char flags)
{
	// MATCH-ONLY: spells out a deleting destructor of a class with no virtual destructor.
	this->fn_00571ade_pair::~fn_00571ade_pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x007073a0
void* std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::fn_007073a0(unsigned char flags)
{
	// MATCH-ONLY: as for 0x00707380.
	this->~pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007074b0
void fn_007074b0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc99; its name is not known.
// FUNCTION: STARFLEETOP 0x00707e10
fn_0074d41f_Object g_00c7fc99;

void fn_00707e30();

// FUNCTION: STARFLEETOP 0x00707e20
void fn_00707e20()
{
	atexit(fn_00707e30);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fc99.
// FUNCTION: STARFLEETOP 0x00707e30
void fn_00707e30()
{
	((std::ios_base::Init*)&g_00c7fc99)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc98; its name is not known.
// FUNCTION: STARFLEETOP 0x00707e70
// FUNCTION: STARFLEETOP 0x00707e60
// FUNCTION: STARFLEETOP 0x00707e50
fn_0074d8ad_Object g_00c7fc98;
