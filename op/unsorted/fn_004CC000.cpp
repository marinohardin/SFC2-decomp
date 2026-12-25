#include "unsorted/tVisStateObject.h"
#include "unsorted/tSFCStatic.h"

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
