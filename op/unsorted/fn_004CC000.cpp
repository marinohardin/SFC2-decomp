#include "unsorted/tVisStateObject.h"

// HYPOTHESIS: the symbol table calls this the destructor, but it constructs the tObjBase, stores
// tVisStateObject's vftable and returns the object, so it is the constructor.
// FUNCTION: STARFLEETOP 0x004cc126
tVisStateObject::tVisStateObject()
{
	field_68 = 0;
	field_64 = 0;
	field_6c = 0;
}
