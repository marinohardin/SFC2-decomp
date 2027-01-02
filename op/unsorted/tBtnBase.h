//	tBtnBase.h: name and base from the exe's RTTI, vftable 0x007b8c04.

#ifndef tBtnBase_h
#define tBtnBase_h 1

#include "unsorted/tVisObject.h"

// No destructor is declared: the deleting destructor 0x00698b00 calls tObjBase's directly.
class tBtnBase : public tObjBase
{
public:
	tBtnBase();	// 0x00698ac0
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// slot 30, 0x00698bf0
	virtual void vfunction37();	// slot 36, new here: 0x00698bd0
	// Takes three image ids into field_60 and shows the current one; false when one has no image.
	// 0x0067de00 passes the fourth a byte: and al, 1; push eax.
	bool fn_00698b20( int a, int b, int c, unsigned char d );

	// HYPOTHESIS: the types and the split of +0x6c, whose low six bits the constructor clears:
	// 0x00698bf0 tests the low four together and sets the other two one at a time.
	int field_60[3];	// HYPOTHESIS: one array; the constructor zeroes the three words as one block
	unsigned int field_6c_0 : 4;
	unsigned int field_6c_4 : 1;
	unsigned int field_6c_5 : 1;
};

// HYPOTHESIS: 0x70, the end of the last member; no allocation confirms it.
typedef char tBtnBase_size_is_0x70[ sizeof( tBtnBase ) == 0x70 ? 1 : -1 ];

#endif	// tBtnBase_h
