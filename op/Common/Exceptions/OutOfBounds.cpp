#include "Common/Exceptions/OutOfBounds.h"

namespace nException
{

// FUNCTION: STARFLEETOP 0x006fd240
tOutOfBounds::tOutOfBounds( const char* object, int32 min, int32 max, int32 value, const char* file, int32 lineNumber )
	: tBaseException( "Out of bounds", file, lineNumber ),
	  fObject( object ),
	  fMin( min ),
	  fMax( max ),
	  fValue( value )
{
}

};

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fd2b0
void fn_006fd2b0()
{
	atexit( fn_004bd431 );
}
