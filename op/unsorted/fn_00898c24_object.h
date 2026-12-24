//	fn_00898c24_object.h: the mouse, the object the pointer at 0x00898c24 holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00898c24_object_h
#define fn_00898c24_object_h 1

// HYPOTHESIS: the mouse at 0x00898c24: slot 9 selects a cursor by name, slot 10 a race's cursor.
class fn_00898c24_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9(const char *name);
	virtual void vfunction10(int kind);
};

extern fn_00898c24_object *g_00898c24;

#endif	// fn_00898c24_object_h
