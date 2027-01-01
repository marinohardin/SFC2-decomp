//	tShadowInt.cpp: tShadowInt (RTTI, vtable 0x007a0df0); original file unknown.

#include "unsorted/tShadowValues.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004a67aa
void fn_004a67aa()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004a67b6
void tShadowInt::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tValue<long> *value = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( value && m08 )
		{
			*m08 = (long)*value;
		}
		break;
	}
}
