#include "unsorted/tVisStateObject.h"
#include "unsorted/tSFCStatic.h"

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x004cc099
void fn_004cc099()
{
	atexit( fn_004bd431 );
}

// The original leaves field_b8 unset here.
// FUNCTION: STARFLEETOP 0x004cc0a5
tSFCStatic::tSFCStatic()
{
	field_a0 = 0;
	field_a4 = 0;
	field_a8 = 0;
	field_ac = 0;
	field_b0 = 0;
	field_b4 = 0;
}

// HYPOTHESIS: the symbol table calls this the destructor, but it constructs the tObjBase, stores
// tVisStateObject's vftable and returns the object, so it is the constructor.
// FUNCTION: STARFLEETOP 0x004cc126
tVisStateObject::tVisStateObject()
{
	field_68 = 0;
	field_64 = 0;
	field_6c = 0;
}

// FUNCTION: STARFLEETOP 0x004cc146 ??_GtVisStateObject@@UAEPAXI@Z
