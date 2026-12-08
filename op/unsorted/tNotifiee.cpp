#include "Tiger/tstring.h"

// FUNCTION: STARFLEETOP 0x006824c0
bool fn_006824c0( tString &name, tString &prefix, tString &suffix )
{
	int32 split = name.find( ".", 0 );
	int32 length = name.mStrLen();
	if ( split < 0 )
	{
		prefix = name;
		suffix = "";
		return false;
	}

	prefix = name.substr( 0, split );
	suffix = name.substr( split + 1, length - split );
	return true;
}
