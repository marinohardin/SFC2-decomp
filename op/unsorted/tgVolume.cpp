#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x00634dd0
tgVolume::tgVolume( const tString &name )
{
	f_04 = name;
}

// FUNCTION: STARFLEETOP 0x00634e50
tVolume tgVolume::mCookie( tVolume &cookie )
{
	f_34 = cookie;
	return f_34;
}
