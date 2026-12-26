//	tNetMsg_kScriptPrimitive.h: tNetMsg_kScriptPrimitive, the network message for a script primitive.
// Evidence:  class (RTTI; original file unknown)

#ifndef tNetMsg_kScriptPrimitive_h
#define tNetMsg_kScriptPrimitive_h 1

#include "Source/network/NetMsgClass.h"

// RTTI: base tNetMsg, vftable 0x007b0490. mGetMap is 0x0052bdf8.
// HYPOTHESIS: the fields are the ones the functions in unsorted/tNetMsg_kScriptPrimitive.cpp store; the map has not been read.
struct tNetMsg_kScriptPrimitive: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	int fField8;
};

#endif	// tNetMsg_kScriptPrimitive_h
