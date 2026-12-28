//	fn_006182b0_owner.h: shared by the units of 0x006182b0 and 0x00611880.

#ifndef fn_006182b0_owner_h
#define fn_006182b0_owner_h 1

#include <windows.h>

// HYPOTHESIS: the owner is not known: two events and the thread started with this.
class fn_006182b0_owner
{
public:
	void fn_006182b0();
	void fn_00618320();
	char fPad[0x15c];
	HANDLE f15c;
	HANDLE f160;
	HANDLE f164;
};

#endif	// fn_006182b0_owner_h
