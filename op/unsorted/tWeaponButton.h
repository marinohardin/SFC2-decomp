//	tWeaponButton.h: tWeaponButton. Its constructor is 0x004d5948.
// Evidence:  class (RTTI; original file unknown)

#ifndef tWeaponButton_h
#define tWeaponButton_h 1

#include "unsorted/tA3WeaponButton.h"

// HYPOTHESIS: a reduced declaration; the size 0x208 is what the factory 0x004d5913 allocates.
// The members past tWeaponButtonBase are not declared yet.
class tWeaponButton : public tWeaponButtonBase
{
public:
	tWeaponButton();
	virtual void vfunction48( int arg );

	char	field_1fc[0x204 - 0x1fc];
	// HYPOTHESIS: the type; 0x004d5cc7 reads a width, a height and an origin from it.
	c_tObjBase_Field4C *field_204;
};

#endif	// tWeaponButton_h
