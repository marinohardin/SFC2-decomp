//	fn_00614270_owner.h: the class whose destructor is STARFLEETOP 0x00614270.

#ifndef fn_00614270_owner_h
#define fn_00614270_owner_h

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the class is not known; its destructor destroys two strings, at +0x04 and +0x10.
// HYPOTHESIS: 0x00614210, just before the destructor, is its constructor; the member 0x0060f950
// builds with it at +0x18 has room for 0x28 bytes.
class fn_00614270_owner
{
public:
	fn_00614270_owner();	// 0x00614210
	~fn_00614270_owner();

	int				field_00;
	fn_0060f640_str	field_04;
	fn_0060f640_str	field_10;
	int				field_1c;
	int				field_20;
	char			pad24[0x28 - 0x24];
};

#endif // fn_00614270_owner_h
