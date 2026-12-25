//	tTextEdit.h: name from the RTTI; original file unknown.

#ifndef tTextEdit_h
#define tTextEdit_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/c_00684c00.h"

// HYPOTHESIS: only what the constructor and the destructors need; the slots are not declared.
// Vftables 0x007b8b1c, and 0x007b8bdc for the tVisNotifiee part at +0xe4.
class tTextEdit : public tControl, public tVisNotifiee
{
public:
	tTextEdit();	// 0x00697160
	virtual ~tTextEdit();	// 0x00698480
	void *scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: names and types unknown; the constructor builds the first four and clears the rest.
	fn_0068a440_Object field_114;
	c_00684c00 field_150;
	c_00684c00 field_180;
	tString field_1b0;
	short field_1d8;
	short field_1da;
	bool field_1dc;
	bool field_1dd;
	unsigned char field_1de[ 0x1e0 - 0x1de ];	// the constructor leaves these alone
	short field_1e0;
	short field_1e2;
};

#endif	// tTextEdit_h
