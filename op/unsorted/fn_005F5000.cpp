// Unit:      unsorted/fn_005F5000.cpp
// Functions: 0x005f58f4 to 0x005f5b18, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the class is not recovered; only the members used here are declared.
class fn_005f58f4_object
{
public:
	void fn_005f58f4();
	void fn_005f5953();
	bool fn_005f5abd();

	int8u	field_00[0xb8];
	tOptex	field_b8;
	int8u	field_cc[0x144 - 0xcc];
	int*	field_144;
	int		field_148;
	int		field_14c;
};

// FUNCTION: STARFLEETOP 0x005f58f4
void fn_005f58f4_object::fn_005f58f4()
{
	tOptex::tGuard lock( &field_b8 );
	fn_005f5953();
	for ( int i = 0; i < 3; i++ ) {
		field_144[i] = 0;
	}
	field_14c = 0;
	lock.Leave();
}

// FUNCTION: STARFLEETOP 0x005f5abd
bool fn_005f58f4_object::fn_005f5abd()
{
	field_b8.Enter();
	bool result = false;
	if ( field_14c != 0 ) {
		if ( field_148 < 0 || field_148 >= field_14c ) {
			field_148 = 0;
		}
		if ( field_144[field_148] != 0 ) {
			result = true;
		} else {
			field_148 = -1;
		}
	}
	field_b8.Leave();
	return result;
}
