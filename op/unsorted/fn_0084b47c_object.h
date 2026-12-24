//	fn_0084b47c_object.h: the object the pointer at 0x0084b47c holds, as the states see it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0084b47c_object_h
#define fn_0084b47c_object_h 1

// HYPOTHESIS: the object at 0x0084b47c.
class fn_0084b47c_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual bool vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10(int aKind);
	virtual void vfunction11(int aKind);
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	// HYPOTHESIS: 0x0047b6e0 calls the next two at +0x50 and +0x54, so one slot more stands
	// before them; their names stay one short of their slots.
	virtual void vfunction18b();
	virtual void vfunction19(int a);
	virtual void vfunction20(double a, int b);
};

#endif	// fn_0084b47c_object_h
