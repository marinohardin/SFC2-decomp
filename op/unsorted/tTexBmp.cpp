#include "unsorted/tTexBmpZip.h"
#include "unsorted/tTexMgrBmp.h"

// The destructor (0x004b65f9, 0x004b6637) is claimed on its inline definition in
// unsorted/tTexBmpZip.h.
// MATCH-ONLY: a use of the class, so that the compiler emits its vtable and both destructors. Not
// a function of the original.
void fn_004b65f9_use( const char *name )
{
	tTexBmp bmp;
	bmp.mInit( name );
}
