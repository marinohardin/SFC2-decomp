//	fn_00524daa_Class.h: the object fn_00426988_Class holds at mdc.
// Evidence:  its destructor 0x00524daa and the allocation in 0x00426bcc (original class unknown)

#ifndef fn_00524daa_Class_h
#define fn_00524daa_Class_h 1

#include "unsorted/fn_005d6a72_list.h"

// HYPOTHESIS: four of the 0x005d6a72 lists at +0, +0xc, +0x18 and +0x54; size 0x64 from the
// allocation in fn_00426bcc. The class declares no destructor: 0x00524daa is taken to be the
// compiler's own.
class fn_00524daa_Class
{
public:
	fn_00524daa_Class();
	void fn_00524ead(int param_1);

	fn_005d6a72_list m00;
	fn_005d6a72_list m0c;
	fn_005d6a72_list m18;
	char pad24[0x30];
	fn_005d6a72_list m54;
	int m60;
};

typedef char fn_00524daa_Class_size_check[ sizeof( fn_00524daa_Class ) == 0x64 ? 1 : -1 ];

#endif // fn_00524daa_Class_h
