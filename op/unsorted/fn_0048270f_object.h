//	fn_0048270f_object.h: the owner of 0x0048270f, 0x004827dc and 0x00481c1d; class and original
//	file unknown.

#ifndef fn_0048270f_object_h
#define fn_0048270f_object_h 1

#include "unsorted/tShipUI.h"

// HYPOTHESIS: the owner of these functions is unknown: a state number at +0xc, a ship
// panel at +0x14 and a word at +0x1118.
class fn_0048270f_object
{
public:
	void fn_0048270f( unsigned char param_1 );
	void fn_004827dc( unsigned char param_1 );
	char fn_00481c1d( void *entry );

	char field_00[0x0c];
	int field_0c;
	char field_10[4];
	tShipUI field_14;	// ends at +0x1118
	int field_1118;
};

#endif
