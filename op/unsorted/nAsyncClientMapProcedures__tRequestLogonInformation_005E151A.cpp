// Unit:      unsorted/nAsyncClientMapProcedures__tRequestLogonInformation_005E151A.cpp
// Functions: 0x005e151a to 0x005e151a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "Common/Settings.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"
#include "unsorted/tMyApp.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// HYPOTHESIS: the object at 0x00898c28 is the application, as in unsorted/fn_0040C26C.cpp.
class fn_0040c28c_object;
extern fn_0040c28c_object g_00898c28;

// Calls the application when the server is a single-threaded, single-player one.
// FUNCTION: STARFLEETOP 0x005e151a
void nAsyncClientMapProcedures::tRequestLogonInformation::fn_005e151a()
{
	long singleThreaded;
	long singlePlayer;
	fn_005d481f()->GetValue( "ServerSetup/Settings/SingleThreaded", &singleThreaded );
	fn_005d481f()->GetValue( "ServerSetup/Settings/SinglePlayer", &singlePlayer );
	if( singleThreaded && singlePlayer )
		( (tMyApp*)&g_00898c28 )->vfunction24();
}
