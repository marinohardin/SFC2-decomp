// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

// HYPOTHESIS: the class of 0x00454fc9 and 0x00454fd5 is unknown (the symbol table gives none
// and no vtable holds them). Only the virtuals at +0x24 and +0x28, signed ints, are evidenced.
#include "unsorted/tValueBase.h"

class fn_00454fc9_Object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual int vfunction10();
	virtual int vfunction11();

	int fn_00454fc9();
	int fn_00454fd5();
	// HYPOTHESIS: 0x00455058 passes itself to 0x00454fe1, so both are taken as members here.
	void fn_00454fe1();
	void fn_00455058(float value);

	char pad04[0xe4 - 4];
	// HYPOTHESIS: a value object; 0x00454fe1 reads the float at +0xfc and calls slots 2 and 3.
	tMinMaxFloat fieldE4;
};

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
