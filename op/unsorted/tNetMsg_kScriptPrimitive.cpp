// Unit:      unsorted/tNetMsg_kScriptPrimitive.cpp
// Functions: 0x00530a98 to 0x00530b28, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"

#include "unsorted/tNetMsg_kScriptPrimitive.h"	// the class; empty lines keep the line numbers








// HYPOTHESIS: each function below sends its argument to every machine as a script primitive, with
// 1, 2 or 3 as the second field. The symbol table calls all three
// tNetMsg_kScriptPrimitive::~tNetMsg_kScriptPrimitive, from the message's vtable, but they read
// one stack argument and no object; they only have a local of this type.
// FUNCTION: STARFLEETOP 0x00530a98
void fn_00530a98(int a1)
{
	if (gNetControl.fn_004317c3())
	{
		tNetMsg_kScriptPrimitive msg;
		msg.fField4 = a1;
		msg.fField8 = 1;
		gNetControl.mQueueMsg(&msg, 0x4b, -1, -1.0);
	}
}

// FUNCTION: STARFLEETOP 0x00530ae0
void fn_00530ae0(int a1)
{
	if (gNetControl.fn_004317c3())
	{
		tNetMsg_kScriptPrimitive msg;
		msg.fField4 = a1;
		msg.fField8 = 2;
		gNetControl.mQueueMsg(&msg, 0x4b, -1, -1.0);
	}
}

// FUNCTION: STARFLEETOP 0x00530b28
void fn_00530b28(int a1)
{
	if (gNetControl.fn_004317c3())
	{
		tNetMsg_kScriptPrimitive msg;
		msg.fField4 = a1;
		msg.fField8 = 3;
		gNetControl.mQueueMsg(&msg, 0x4b, -1, -1.0);
	}
}
