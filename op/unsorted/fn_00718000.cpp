// Unit:      unsorted/fn_00718000.cpp
// Functions: 0x00718510 to 0x00718680, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0041a2f0_ostream.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/MemberCallback.h"

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include <ostream>
#include <ios>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; its destructor wrapper is at 0x00718590.
void fn_00718590();

// MATCH-ONLY: the members of nSwitch::tAddress this function reads, which the class declares only
// for units that define SWITCH_ADDRESS_MEMBERS, and as protected.
struct fn_00718510_view
{
	int8u field_0[0x28];
	int32u field_28;
	int32u field_2c;
	bool fTempAddress;
};

// FUNCTION: STARFLEETOP 0x00718510
std::ostream& __cdecl fn_00718510( std::ostream& stream, const nSwitch::tAddress* address )
{
	const fn_00718510_view* view = (const fn_00718510_view*)address;

	if( view->fTempAddress )
	{
		stream << "T" << view->field_28 << ":" << view->field_2c;
	}
	else
	{
		stream << view->field_28 << ":" << view->field_2c;
	}

	return stream;
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd9d; its name is not known.
// FUNCTION: STARFLEETOP 0x00718570
fn_0074d41f_Object g_00c7fd9d;

// FUNCTION: STARFLEETOP 0x00718580
void fn_00718580()
{
	atexit(fn_00718590);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fd9d; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x00718590
void fn_00718590()
{
	((std::ios_base::Init*)&g_00c7fd9d)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd9c; its name is not known.
// FUNCTION: STARFLEETOP 0x007185d0
// FUNCTION: STARFLEETOP 0x007185c0
// FUNCTION: STARFLEETOP 0x007185b0
fn_0074d8ad_Object g_00c7fd9c;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: the vtable names 0x007185e0 as slot 2, which is operator() (slot 1 is Callback).
// FUNCTION: STARFLEETOP 0x007185e0
void tMemberCallback<nSwitch::tAddress,long>::operator()( long result )
{
	( fpMemberClass->*fpMemberFunction )( result );
}

// FUNCTION: STARFLEETOP 0x00718650
void fn_00718650()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00718660
void fn_00718660()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00718670
void fn_00718670()
{
	atexit(fn_004bd431);
}
