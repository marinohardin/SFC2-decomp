//	Functions of the page at 0x00635000 with no unit evidence.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x00635050
tgDir::tgDir( const tString &name, tVolume volume, tDir parent )
{
	f_04 = volume;
	f_14 = parent;
	f_24 = name;
}
