#include "unsorted/tHud3D.h"

// The deleting destructor expands the destructor, so the destructor is inline.
// FUNCTION: STARFLEETOP 0x004b0a15
inline tHud3D::~tHud3D()
{
}

// The compiler's deleting destructor.
// FUNCTION: STARFLEETOP 0x004b0a1c ??_GtHud3D@@UAEPAXI@Z

// MATCH-ONLY: never called; the unwind entry of the local calls the destructor out of line,
// which makes VC6 emit it here.
void fn_004b0a15_use( void (*pfn)() )
{
	tHud3D hud;
	pfn();
}
