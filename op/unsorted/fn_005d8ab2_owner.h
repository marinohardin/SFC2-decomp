//	fn_005d8ab2_owner.h: the class 0x005d8ab2 is claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d8ab2_owner_h
#define fn_005d8ab2_owner_h 1

#include "Common/Callback.h"
#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the class of 0x005d8ab2 is not known; only its callback at +0x12c is read.
class fn_005d8ab2_owner
{
public:
	void fn_005d8ab2( WONAPI::SmartPtr< WONAPI::AsyncOp > op );

	char				field_00[ 0x12c ];
	tCallback<int32>*	field_12c;
};

#endif	// fn_005d8ab2_owner_h
