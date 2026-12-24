// Unit:      unsorted/fn_00407000.cpp
// Functions: 0x004078c6 to 0x00407c12, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tgfsys.h"

class tSFCStream;

void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);

// HYPOTHESIS: a global std::string at 0x008931b0; its name is not known.
// FUNCTION: STARFLEETOP 0x00407933
// FUNCTION: STARFLEETOP 0x00407900
std::string g_008931b0 = "Race";

// HYPOTHESIS: a global std::string at 0x00893198; its name is not known.
// FUNCTION: STARFLEETOP 0x00407999
// FUNCTION: STARFLEETOP 0x00407966
std::string g_00893198 = "End";

// HYPOTHESIS: a record of a count, two numbers and a number of shots; its class is unknown.
class fn_004079c2_Obj
{
public:
	long field_00;
	long field_04;
	long field_08;
	char field_0c;
	void fn_004079c2(tSFCStream &s, unsigned char mode);
};

// FUNCTION: STARFLEETOP 0x004079c2
void fn_004079c2_Obj::fn_004079c2(tSFCStream &s, unsigned char mode)
{
	fn_0040e9df(&field_00, s, mode, "fNumber");
	if (field_00 > 0)
	{
		fn_0040ec85(4, &field_04, s, mode, "fNumber");
		fn_0040ec85(4, &field_08, s, mode, "fNumber");
		fn_0040ec85(1, &field_0c, s, mode, "fNumberOfShots");
	}
	else if ((mode & 1) > 0)
	{
		field_04 = -1;
		field_08 = -1;
		field_0c = -1;
	}
}

// HYPOTHESIS: the session overrides the second virtual with an out-of-line copy, as it does the first.
// FUNCTION: STARFLEETOP 0x00407c12
void tSession::mInvalidate( void )
{
	fCookie = kInvalidCookie;
}
