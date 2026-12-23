// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

#include "unsorted/fn_00454fc9_Object.h"

// FUNCTION: STARFLEETOP 0x00454fc9
int fn_00454fc9_Object::fn_00454fc9()
{
	int count = vfunction11();
	if (count < 0)
		count = 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x00454fd5
int fn_00454fc9_Object::fn_00454fd5()
{
	int count = vfunction10();
	if (count < 0)
		count = 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x00454fe1
void fn_00454fc9_Object::fn_00454fe1()
{
	int level = (int)fieldE4;
	if (level < 0)
	{
		level = 0;
		fieldE4.vfunction4(0);
	}
	if (level > fn_00454fd5())
	{
		level = fn_00454fd5();
		fieldE4.vfunction4((float)level);
	}
	fieldE4.vfunction3((float)level);
}

// FUNCTION: STARFLEETOP 0x00455058
void fn_00454fc9_Object::fn_00455058(float value)
{
	// MATCH-ONLY: the local makes the argument load ahead of the prologue's copy of this.
	float level = value;
	tMinMaxFloat *target = &fieldE4;
	target->vfunction3(level + 0.5);
	fn_00454fe1();
}
