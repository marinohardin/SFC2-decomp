// Unit:      unsorted/fn_004CACAF.cpp
// Functions: 0x004cacaf to 0x004cadaa, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCAppConnector.h"
#include "unsorted/fn_004bf6b9_owner.h"

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x004caca3
void fn_004caca3()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the global connector; its name is not known. Other units declare the address as a
// fn_004bf6b9_owner, which describes the same layout.
// FUNCTION: STARFLEETOP 0x004cada0
// FUNCTION: STARFLEETOP 0x004cad94
// FUNCTION: STARFLEETOP 0x004cad8a
tSFCAppConnector g_009254f8;

// HYPOTHESIS: a byte that gates the class's functions; its meaning is not known.
extern unsigned char g_0092553c;
// HYPOTHESIS: the name the connector is entered under.
extern const char *g_00854c8c;

void fn_00671d80( long arg1, long arg2 );
int fn_004cae4d( int param_1, int param_2 );

// FUNCTION: STARFLEETOP 0x004cadaa
tSFCAppConnector::tSFCAppConnector()
{
	g_0092553c = 1;
	m40 = 0;
	m41 = 0;
	fn_00671d80( (long)this, (long)g_00854c8c );
	m28 = (int)fn_004cae4d;
	( (fn_004bf6b9_owner*)this )->fn_004cb14a();
}
