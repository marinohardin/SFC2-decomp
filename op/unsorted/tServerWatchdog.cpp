#include "unsorted/tServerWatchdog.h"
#include "Common/Log/LogStream.h"
#include "Switch/DataHandler.h"

#include <windows.h>

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d4aba
void fn_005d4aba()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d4ac6
tServerWatchdog::tServerWatchdog( const std::string& text, const nSwitch::tUniqueName& name )
	: nSwitch::tCreateHandler( name ),
	  field_34( text ),
	  field_44( name )
{
	// HYPOTHESIS: the same pointer at +0x74 that vfunction5 reads.
	*(nSwitch::tDataHandler**)( (char*)this + 0x74 ) = NULL;
}

// FUNCTION: STARFLEETOP 0x005d4b34
// FUNCTION: STARFLEETOP 0x005d4b50
tServerWatchdog::~tServerWatchdog()
{
	vfunction5();
}

// FUNCTION: STARFLEETOP 0x005d4ba5
void tServerWatchdog::vfunction4( void )
{
	field_74 = vfunction2();
}

// FUNCTION: STARFLEETOP 0x005d4bb2
void tServerWatchdog::vfunction5()
{
	// HYPOTHESIS: the pointer at +0x74 lies inside field_44 as the header declares it, so that
	// layout is not settled; the handler's slot 0 stores a pointer to a flag.
	nSwitch::tDataHandler*& handler = *(nSwitch::tDataHandler**)( (char*)this + 0x74 );
	if( handler )
	{
		int32u* address = (int32u*)&field_44;
		fn_00716040( nLog::info << "Shutting down ", address ) << nLog::report;
		bool done = false;
		handler->fn_slot0( (int32u)&done );
		while( !done )
		{
			Sleep( 500 );
		}
		handler = NULL;
		fn_00716040( nLog::info << "Shutdown complete ", address ) << nLog::report;
	}
}

// FUNCTION: STARFLEETOP 0x005d4c2e
bool tServerWatchdog::vfunction8( void )
{
	return field_74 ? true : false;
}
