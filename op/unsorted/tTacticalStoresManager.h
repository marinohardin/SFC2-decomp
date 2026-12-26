//	tTacticalStoresManager.h: tTacticalStoresManager (RTTI, vtable 0x0079cb64).
// Evidence:  class (RTTI; original file unknown)

#ifndef tTacticalStoresManager_h
#define tTacticalStoresManager_h 1

#include "unsorted/fn_005717f7_vector.h"	// includes <vector>

class tObject_0041018e_arg;

// HYPOTHESIS: 0x1c bytes; tShipSystemsExt holds one at +0x984 with its next member at +0x9a0.
class tTacticalStoresManager
{
public:
	// body at 0x00441d6c
	tTacticalStoresManager();
	virtual ~tTacticalStoresManager();

	// HYPOTHESIS: a 10-byte setter at 0x005e4a72 that tShipSystemManager shares (identical
	// bodies folded by the linker); tShipSystemsExt's constructor passes it its argument.
	void fn_005e4a72( int param_1 );

	// HYPOTHESIS: the receiving end of the stores messages (0x5f to 0x66), by the handlers it
	// calls on the same object; the arguments are those of tEntity's vfunction7.
	bool fn_00441dfd( tObject_0041018e_arg *header, const unsigned char *buffer );

	int m04;
	// not set by the constructor
	int m08;
	// HYPOTHESIS: a std::vector of owned pointers (the constructor copies an empty allocator byte
	// and clears three pointers; the destructor deletes the entries and destroys it through
	// 0x00571a7a); the element type is not known.
	fn_005717f7_vector m0c;
};

#endif	// tTacticalStoresManager_h
