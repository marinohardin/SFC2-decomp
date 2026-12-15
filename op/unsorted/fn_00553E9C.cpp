#include "unsorted/tClientCharacter.h"
#include "unsorted/tAddItem.h"

// MATCH-ONLY: the vector teardown written out; VC6 /O1 leaves std::vector's destructor out of
// line, so a vector member would compile to a jump to it.
// FUNCTION: STARFLEETOP 0x00553f6d
tAddItem::~tAddItem()
{
	tClientCharacter* last = field_08;
	for (tClientCharacter* item = field_04; item != last; ++item)
		item->~tClientCharacter();
	operator delete(field_04);
	field_04 = 0;
	field_08 = 0;
	field_0c = 0;
}
