// Unit:      unsorted/fn_0054EFC2.cpp
// Functions: 0x0054efc2 to 0x0054efe5, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include "Common/DataStore/DataStoreInput.h"

namespace nDataStore {
// MATCH-ONLY: operator>>( int16u& ) is declared inline in Common/DataStore, so the compiler emits its
// out-of-line copy (0x0054efc2) only for a use it cannot inline; this pointer is that use.
tInput& (tInput::*gEmitInputReadInt16u)( int16u& ) = &tInput::operator>>;

// FUNCTION: STARFLEETOP 0x0054efc2
tInput& tInput::operator>>( int16u& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}
}

class fn_0054efe0_owner
{
public:
	int fn_0054efe0();

	char pad_00[0x18];
	unsigned short field_18;
};

// FUNCTION: STARFLEETOP 0x0054efe0
int fn_0054efe0_owner::fn_0054efe0()
{
	return field_18;
}

class fn_0054efe5_owner
{
public:
	int fn_0054efe5();

	char pad_00[0x1a];
	unsigned short field_1a;
};

// FUNCTION: STARFLEETOP 0x0054efe5
int fn_0054efe5_owner::fn_0054efe5()
{
	return field_1a;
}
