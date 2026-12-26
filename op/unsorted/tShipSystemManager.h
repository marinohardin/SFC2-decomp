//	tShipSystemManager.h: tShipSystemManager (RTTI, vtable 0x0079cbe4).
// Evidence:  class (RTTI; original file unknown)

#ifndef tShipSystemManager_h
#define tShipSystemManager_h 1

#include "unsorted/fn_005717f7_vector.h"	// includes <vector>

class tObject_0041018e_arg;

// HYPOTHESIS: 0x1c bytes; tShipSystemsExt holds one at +0x968 with its next member at +0x984.
class tShipSystemManager
{
public:
	// body at 0x00442bf0
	tShipSystemManager();
	virtual ~tShipSystemManager();

	// HYPOTHESIS: a 10-byte setter at 0x005e4a72 that tTacticalStoresManager shares (identical
	// bodies folded by the linker); tShipSystemsExt's constructor passes it its argument.
	void fn_005e4a72( int param_1 );

	// HYPOTHESIS: the parameters and the return type; 0x00448efd calls it with none.
	void fn_00442c87();

	// HYPOTHESIS: applies damage to a system of the ship whose ID is m04 when the entity
	// manager's 0x004235f0 accepts the ID, else sends it as net message 0x53 (0x00442f28 is the
	// same for 0x54 and 0x004437f8). The message dispatcher at 0x00442d16 calls fn_004434c3
	// with the two fields of message 0x53.
	void fn_00442eb5( int param_1, int param_2 );
	// HYPOTHESIS: the local half of fn_00442eb5 (821 bytes); the return type is not known.
	void fn_004434c3( int param_1, int param_2 );

	// HYPOTHESIS: the receiving end of the system messages (0x53 to 0x5b), by the handlers it
	// calls on the same object; the arguments are those of tEntity's vfunction7.
	bool fn_00442d16( tObject_0041018e_arg *header, const unsigned char *buffer );

	// HYPOTHESIS: the owning ship's entity ID; the constructor sets it to -1.
	int m04;
	// the owning ship (0x004434c3 reads its systems at +0xad4); not set by the constructor
	class tEntityShip *m08;
	// HYPOTHESIS: a std::vector of pointers, as in tTacticalStoresManager (the constructor copies
	// an empty allocator byte and clears three pointers); the element type is not known.
	fn_005717f7_vector m0c;
};

typedef char tShipSystemManager_size_is_0x1c[ sizeof( tShipSystemManager ) == 0x1c ? 1 : -1 ];

#endif	// tShipSystemManager_h
