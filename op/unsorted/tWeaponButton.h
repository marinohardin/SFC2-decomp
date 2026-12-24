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
	// 0x004d5d9a: tNotifiee's slot 0, on the part at +0x110.
	virtual void vfunction1( long param_1 );
	virtual void vfunction8( const tRect *area );
	virtual void vfunction48( int arg );
	// 0x004d5f3f and 0x004d5f91 (slots 61 and 62), new in this class: 0x004d5d9a passes the
	// stat's byte at +0x8 and its value at +0x34.
	virtual void vfunction62( char state );
	virtual void vfunction63( int n );

	int		field_1fc;	// the value 0x004d5f91 is given; 3 to 0x2f pick an arc image
	c_tScrollBar_FieldA8 *field_200;	// an image 0x004d59df draws
	// HYPOTHESIS: the type; 0x004d5cc7 reads a width, a height and an origin from it.
	c_tObjBase_Field4C *field_204;
};

#endif	// tWeaponButton_h
