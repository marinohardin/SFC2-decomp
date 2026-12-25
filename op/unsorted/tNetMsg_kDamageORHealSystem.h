//	tNetMsg_kDamageORHealSystem.h: tNetMsg_kDamageORHealSystem, a network message.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#ifndef tNetMsg_kDamageORHealSystem_h
#define tNetMsg_kDamageORHealSystem_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two four-byte fields, from the 12 bytes the map at 0x00840ad4 has before the next data; names and types unknown.
struct tNetMsg_kDamageORHealSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: field_0x4 is an entity ID; the two arguments are the fields of the message sent on.
	// HYPOTHESIS: the symbol table calls 0x00442eb5 the destructor, but it takes two arguments;
	// it is the message 0x53 twin of fn_00442f28.
	void fn_00442eb5( int a, int b );
	void fn_00442f28( int a, int b );
	void fn_004437f8( int a, int b );
	int field_0x4;
	int field_0x8;
};

#endif	// tNetMsg_kDamageORHealSystem_h
