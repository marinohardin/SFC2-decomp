// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

// HYPOTHESIS: the class of 0x00454fc9 is unknown (the symbol table gives none and no vtable
// holds the function). Only the virtual at +0x28, which returns a signed int, is evidenced.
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
	virtual void vfunction10();
	virtual int vfunction11();

	int fn_00454fc9();
};

// FUNCTION: STARFLEETOP 0x00454fc9
int fn_00454fc9_Object::fn_00454fc9()
{
	int count = vfunction11();
	if (count < 0)
		count = 0;
	return count;
}
