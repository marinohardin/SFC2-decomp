// Unit:      unsorted/tTigerQ3BltPart.cpp
// Functions: 0x006943d0 to 0x00694530, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <windows.h>
#include <string.h>
#include "unsorted/tTigerQ3BltPart.h"
#include "Tiger/tsay.h"
#include "Tiger/tgthread.h"

typedef void (*fn_006c9980_Message)( const char *message );

extern tSay g_00c693a0;	// HYPOTHESIS: the tSay the warning below goes through
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences that warning

// FUNCTION: STARFLEETOP 0x006943d0
tTigerQ3BltPart::tTigerQ3BltPart()
{
	field_0c = 0;
	field_0d = 0;
	field_10 = 0;
	field_14 = 0;
	field_18 = 0;
	field_1c = 0;
	field_20 = 0;
	field_22 = 0;
	memset( field_24, 0, sizeof( field_24 ) );
	field_424 = 0;
	field_428 = 0;
	field_42c = 0;
	field_430 = 0;
}

// FUNCTION: STARFLEETOP 0x00694430
unsigned char tTigerQ3BltPart::fn_00694430( int arg1, int arg2, unsigned int width, int height )
{
	field_14 = ( ( width * 16 + 31 ) >> 3 ) & ~3;
	field_10 = new char[ field_14 * height ];
	if ( !field_10 )
		return 0;

	field_42c = field_10;
	field_18 = width;
	field_0c = 1;
	field_0d = 0;
	field_1c = height;
	field_20 = 0;
	field_22 = 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694490
void tTigerQ3BltPart::fn_00694490()
{
	if ( field_42c )
	{
		delete field_42c;
		field_42c = 0;
	}
	field_0c = 0;
	field_0d = 0;
	field_10 = 0;
	field_14 = 0;
	field_18 = 0;
	field_1c = 0;
	field_20 = 0;
	field_22 = 0;
	memset( field_24, 0, sizeof( field_24 ) );
	field_424 = 0;
	field_428 = 0;
	field_42c = 0;
	field_430 = 0;
}

// FUNCTION: STARFLEETOP 0x00694500
unsigned char tTigerQ3BltPart::fn_00694500( int arg1 )
{
	if ( !g_00c69414 )
	{
		const char* message = "tTigerQ3BltPart::mSetPalette(): Running in 16bit mode!\n";
		( (fn_006c9980_Message)LogThreadEvent )( message );
		g_00c693a0.mSay( message );
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694530
unsigned char tTigerQ3BltPart::fn_00694530( int arg1, int arg2, int width, int height, int x, int y )
{
	if ( field_424 )
	{
		RECT rect;
		rect.left = x;
		rect.top = y;
		rect.right = width + x;
		rect.bottom = height + y;
		field_424( &rect, field_428 );
	}
	return 1;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006945b0_Type
{
	~g_006945b0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006945b0 _$E15
g_006945b0_Type g_006945b0;
