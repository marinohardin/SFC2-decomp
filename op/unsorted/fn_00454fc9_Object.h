//	fn_00454fc9_Object.h: the class of 0x00454fc9 to 0x00455058.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00454fc9_Object_h
#define fn_00454fc9_Object_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the class of 0x00454fc9 and 0x00454fd5 is unknown (the symbol table gives none
// and no vtable holds them). Only the virtuals at +0x24 and +0x28, signed ints, are evidenced.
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

#endif	// fn_00454fc9_Object_h
