// Unit:      unsorted/fn_006FD600.cpp
// Functions: 0x006fd600 to 0x006fd7c0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/BaseException.h"
#include "Common/Thread/Optex.h"

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

namespace nException
{

// The linker shares this body with nDatabase::tID::GetObjectID (both return the field at +0x0c).
// FUNCTION: STARFLEETOP 0x006fd600
const char* tBaseException::GetFile() throw()
{
	return fpFileName;
}

// FUNCTION: STARFLEETOP 0x006fd610
int32 tBaseException::GetLineNumber() throw()
{
	return fLineNumber;
}

};

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fd670
void fn_006fd670()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fd680
void fn_006fd680()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fd690
void fn_006fd690()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f8a1; its name is not known.
// FUNCTION: STARFLEETOP 0x006fd6d0
// FUNCTION: STARFLEETOP 0x006fd6c0
// FUNCTION: STARFLEETOP 0x006fd6b0
fn_0074d41f_Object g_00c7f8a1;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f8a0; its name is not known.
// FUNCTION: STARFLEETOP 0x006fd710
// FUNCTION: STARFLEETOP 0x006fd700
// FUNCTION: STARFLEETOP 0x006fd6f0
fn_0074d8ad_Object g_00c7f8a0;

#include "unsorted/fn_006fd720_owner.h"






// FUNCTION: STARFLEETOP 0x006fd720
void fn_006fd720_owner::fn_006fd720( bool value )
{
	fTreatWindows98As95 = value;
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fd750
void fn_006fd750()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f8ad; its name is not known.
// FUNCTION: STARFLEETOP 0x006fd790
// FUNCTION: STARFLEETOP 0x006fd780
// FUNCTION: STARFLEETOP 0x006fd770
fn_0074d41f_Object g_00c7f8ad;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f8ac; its name is not known.
// FUNCTION: STARFLEETOP 0x006fd7d0
// FUNCTION: STARFLEETOP 0x006fd7c0
// FUNCTION: STARFLEETOP 0x006fd7b0
fn_0074d8ad_Object g_00c7f8ac;
