//	tTextEdit.h: name from the RTTI; original file unknown.

#ifndef tTextEdit_h
#define tTextEdit_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

// HYPOTHESIS: only what the destructors need; the rest of the class is not declared. Vftables
// 0x007b8b1c, and 0x007b8bdc for the tVisNotifiee part at +0xe4.
class tTextEdit : public tControl, public tVisNotifiee
{
public:
	virtual ~tTextEdit();	// 0x00698480
	void *scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: names and the bytes between unknown; the destructor shows the two strings.
	tString field_114;
	unsigned char field_13c[ 0x1b0 - 0x13c ];
	tString field_1b0;
};

#endif	// tTextEdit_h
