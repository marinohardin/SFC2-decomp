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

#include "unsorted/fn_005f58f4_object.h"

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

#include "unsorted/tSupplyDockShipInfo.h"

// HYPOTHESIS: the name pointer at 0x00878970, initially pointing to "Spacedock".
extern const char* g_00878970;
// The names of the four radio buttons ("SpacedockRadio_Shuttles" and so on).
extern void *g_0084bc40[4];

// Defined in unsorted/fn_004D2000.cpp; no header declares it.
int __stdcall fn_004d269b( int a, int b, char c );

// Ends the ships' pages and switches the four radio buttons off.
// FUNCTION: STARFLEETOP 0x005f5953
void fn_005f58f4_object::fn_005f5953()
{
	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	tOptex::tGuard lock( &field_b8 );
	if ( field_144 != 0 ) {
		for ( int i = 0; i < 3; i++ ) {
			if ( field_144[i] != 0 ) {
				delete field_144[i];
				field_144[i] = 0;
			}
		}
	}
	field_14c = 0;
	for ( int j = 0; j < 4; j++ ) {
		( field_d8.*enable.member )( (int)g_00878970, (int)g_0084bc40[j], false );
	}
	lock.Leave();
}

// Shows another ship's page, on the panel the last one was showing.
// FUNCTION: STARFLEETOP 0x005f59f7
void fn_005f58f4_object::fn_005f59f7( long index )
{
	tOptex::tGuard lock( &field_b8 );
	if ( index > -1 && index < field_14c && field_144[index] != 0 ) {
		long panel = field_168;
		if ( index == field_148 ) {
			if ( field_144[field_148] != 0 ) {
				field_144[field_148]->fn_00487d9b( 1 );
			}
		} else if ( field_148 != -1 && field_144[field_148] != 0 ) {
			panel = field_144[field_148]->fn_00487ddd();
			field_144[field_148]->fn_00487d9b( 0 );
		}
		field_148 = index;
		field_168 = field_144[index]->fn_00487d25( panel );
	}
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
