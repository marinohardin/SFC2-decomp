#define DATASTORE_OUT_OF_LINE_BUFFER_GET
// Unit:      unsorted/fn_0072E880.cpp
// Functions: 0x0072e880 to 0x0072eaa0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nSwitch__tUniqueNameReplaced.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <ios>

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0072e880
const tID& tDatabaseObjectUpdate::GetUpdateID() const
{
	return field_0c;
}

}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0072e8b0
void fn_0072e8b0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fded; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e8d0
fn_0074d41f_Object g_00c7fded;

// HYPOTHESIS: the atexit registration of a global.
void fn_0072e8f0();

// FUNCTION: STARFLEETOP 0x0072e8e0
void fn_0072e8e0()
{
	atexit(fn_0072e8f0);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the object at 0x00c7fded,
// a std::ios_base::Init by what it calls; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x0072e8f0
void fn_0072e8f0()
{
	((std::ios_base::Init*)&g_00c7fded)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdec; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e930
// FUNCTION: STARFLEETOP 0x0072e920
// FUNCTION: STARFLEETOP 0x0072e910
fn_0074d8ad_Object g_00c7fdec;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf1; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e970
// FUNCTION: STARFLEETOP 0x0072e960
// FUNCTION: STARFLEETOP 0x0072e950
fn_0074d41f_Object g_00c7fdf1;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf0; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e9b0
// FUNCTION: STARFLEETOP 0x0072e9a0
// FUNCTION: STARFLEETOP 0x0072e990
fn_0074d8ad_Object g_00c7fdf0;

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0072e9e0
void fn_0072e9e0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf5; its name is not known.
// FUNCTION: STARFLEETOP 0x0072ea20
// FUNCTION: STARFLEETOP 0x0072ea10
// FUNCTION: STARFLEETOP 0x0072ea00
fn_0074d41f_Object g_00c7fdf5;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf4; its name is not known.
// FUNCTION: STARFLEETOP 0x0072ea60
// FUNCTION: STARFLEETOP 0x0072ea50
// FUNCTION: STARFLEETOP 0x0072ea40
fn_0074d8ad_Object g_00c7fdf4;

// FUNCTION: STARFLEETOP 0x0072ea70
void nSwitch::tUniqueNameReplaced::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_3c;
}

// FUNCTION: STARFLEETOP 0x0072eaa0
void nSwitch::tUniqueNameReplaced::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_3c;
}
