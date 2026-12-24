//	fn_0060ceba_Object.h: the class whose constructor is 0x0060ceba (fn_0060CE78.cpp defines it).
// Evidence:  calls (original name and file unknown)

#ifndef fn_0060ceba_Object_h
#define fn_0060ceba_Object_h 1

class fn_0060cfe2_Object;

// HYPOTHESIS: an unnamed class whose first member points to a fn_0060cfe2_Object.
// HYPOTHESIS: the same class as C_0060cf03, which unsorted/fn_0060C000.cpp declares for the object
// at +0x00 of tObject_0090b730; its destructor is 0x0060cf03.
class fn_0060ceba_Object
{
public:
	fn_0060ceba_Object();
	fn_0060ceba_Object(int param_1);
	~fn_0060ceba_Object();
	void fn_0060cef7();	// HYPOTHESIS: 0x00434439 calls it with no arguments and ignores any result
	void fn_0060cf1a(int param_1);
	void fn_0060cf28(int param_1);

	fn_0060cfe2_Object	*field_00;
};

#endif	// fn_0060ceba_Object_h
