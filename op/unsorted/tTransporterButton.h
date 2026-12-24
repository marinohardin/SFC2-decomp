//	tTransporterButton.h: tTransporterButton, an image button of the transporter panel.
// Evidence:  class (RTTI: type descriptor 0x0084e4c8, vftable 0x007a61c4; original file unknown)

#ifndef tTransporterButton_h
#define tTransporterButton_h 1

#include "unsorted/tVarImageBtn.h"

class tTransporterSystem;

// HYPOTHESIS: a tVarImageBtn, as tShuttleButton is: tTransporterPanel's constructor (0x004931c2)
// casts it from one. Object size
// 0x188: 0x004d6da8 allocates it and holds the constructor inline.
class tTransporterButton : public tVarImageBtn
{
public:
	tTransporterButton() : field_180( 0 ) {}
	// HYPOTHESIS: an inline setter: 0x0049333a holds four copies of its body, two with zeros. The
	// original name is not known.
	void fn_inline_setItem( tTransporterSystem *system, int item );
	// 0x004d6e12: the override of tControl's slot 42.
	virtual void vfunction43( tPoint pt );

	tTransporterSystem *field_180;	// the transporters that hold the item, or 0
	// The item's kind (0 to 28), with 0x80 added for one of the other ship's.
	int field_184;
};

inline void tTransporterButton::fn_inline_setItem( tTransporterSystem *system, int item )
{
	field_180 = system;
	field_184 = item;
	bool empty = system == 0;
	field_17c = empty;
}

#endif	// tTransporterButton_h
