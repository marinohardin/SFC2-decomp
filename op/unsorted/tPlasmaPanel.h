//	tPlasmaPanel.h: tPlasmaPanel, moved from tPlasmaPanel.cpp for 0x0048f689, which adds the
//	constructor.

#ifndef tPlasmaPanel_h
#define tPlasmaPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0724: tArea6Panel's slots 3, 4 and 6 overridden (slot 3 0x00491726, slot 4
// 0x0049189e).
class tPlasmaPanel : public tArea6Panel
{
public:
	tPlasmaPanel( tBaseWeapon *weapon );				// 0x004916bc
	// HYPOTHESIS: the override of slot 3, under its address because it has no recovered name.
	void fn_00491726();
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	// HYPOTHESIS: a member of this class by neighbourhood and its use of the panel's fields.
	void fn_004917a9();

	unsigned char field_0c;		// HYPOTHESIS: which of the plasma radios the panel uses
};

#endif // tPlasmaPanel_h
