// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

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
