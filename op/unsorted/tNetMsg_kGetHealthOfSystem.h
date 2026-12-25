//	tNetMsg_kGetHealthOfSystem.h: tNetMsg_kGetHealthOfSystem, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cc0c; original file unknown)

#ifndef tNetMsg_kGetHealthOfSystem_h
#define tNetMsg_kGetHealthOfSystem_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: one int at 0x4, from the stores of 0x00443089 and 0x004430f9; its name is unknown.
struct tNetMsg_kGetHealthOfSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the symbol table calls 0x00443089 and 0x004430f9 destructors, but they take
	// an argument; each runs locally or sends the message on.
	void fn_00443089( int a );
	void fn_004430f9( int a );

	int field_0x4;
};

#endif	// tNetMsg_kGetHealthOfSystem_h
