//	tTableBox.h: tTableBox, a visual object that adds no destructor of its own.
// Evidence:  class (RTTI: tTableBox, vftable 0x007b7e84; original file unknown)

#ifndef tTableBox_h
#define tTableBox_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: 0x00687690 is tTableBox's implicit destructor: it is tVisObject's, expanded, and
// stores no vftable of tTableBox. Only what its functions need is declared.
class tTableBox : public tVisObject
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which expands the constructor
	tTableBox() { field_40 |= 8; }
#endif
#ifdef TVISOBJECT_OUT_OF_LINE_DESTRUCTOR
	// MATCH-ONLY: declared for the unit that only calls it (0x00687690), so that no copy is made there.
	virtual ~tTableBox();
#endif
	// MATCH-ONLY: the name the deleting destructor (0x00687670) calls the destructor by.
	void fn_00687690()
	{
		this->tTableBox::~tTableBox();
	}
	tTableBox *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: slot 36 of the vftable 0x007b7e84 (tVisObject::vfunction37): makes the objects of
	// the table's cells and places them. Not virtual here, as tVisObject's own is not.
	void fn_00689a50( tAsset *asset );
};

#endif	// tTableBox_h
