#include "unsorted/tTexBmpZip.h"
#include "unsorted/tTexMgrBmp.h"

// The destructor (0x004b65f9, 0x004b6637) is claimed on its inline definition in
// unsorted/tTexBmpZip.h.
// tTexBmpZip's scalar deleting destructor; its implicit destructor is expanded in it.
// FUNCTION: STARFLEETOP 0x004b661b ??_GtTexBmpZip@@UAEPAXI@Z

// MATCH-ONLY: a use of the class, so that the compiler emits its vtable and both destructors. Not
// a function of the original.
void fn_004b65f9_use( const char *name )
{
	tTexBmp bmp;
	bmp.mInit( name );
}

// MATCH-ONLY: a use of the derived class, so that the compiler emits its deleting destructor. Not
// a function of the original.
void fn_004b661b_use( const char *name )
{
	tTexBmpZip bmp( 0 );
	bmp.mInit( name );
}
