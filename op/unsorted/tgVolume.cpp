#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"

// HYPOTHESIS: the build stores f_34's session cookie once more after the tVolume vtable pointer
// (tVolume's inline constructor in Tiger/tgfsys.h); the original does not.
// FUNCTION: STARFLEETOP 0x00634dd0
tgVolume::tgVolume( const tString &name )
{
	f_04 = name;
}
