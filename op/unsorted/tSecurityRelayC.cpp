#include <string>
#include "Common/DataStore/Streamable.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/tRelay.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"

#include "unsorted/nStoredProcedureArguments__tDisconnectAuthenticatedClient.h"
// The class is in unsorted/nStoredProcedureArguments__tDisconnectAuthenticatedClient.h; empty lines keep the line numbers.



#include "Tiger/tvectormath.h"
extern "C" int atexit(void (*func)(void));
void fn_004bd431();
// HYPOTHESIS: the atexit registration of a global whose initializer is not identified.
// FUNCTION: STARFLEETOP 0x00606cbb
void fn_00606cbb()
{
	atexit( fn_004bd431 );
}
// HYPOTHESIS: a global tMatrix at 0x00c3a3f0; its name is not known.
// FUNCTION: STARFLEETOP 0x00606ccc
tMatrix g_00c3a3f0;

// The SDK's inline destructor, which the original expands in the destructor below.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tSecurityRelayC.h"










// FUNCTION: STARFLEETOP 0x00606cde
tSecurityRelayC::tSecurityRelayC() :
	field_d0( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00606d26
// FUNCTION: STARFLEETOP 0x00606d42
tSecurityRelayC::~tSecurityRelayC()
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tDisconnectAuthenticatedClient request( ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a92f() );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( fn_005d27f1()->fn_005d34d7().Get(), 4, &request );
}

// FUNCTION: STARFLEETOP 0x00606e50
bool tSecurityRelayC::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	guard.Leave();
	return false;
}
