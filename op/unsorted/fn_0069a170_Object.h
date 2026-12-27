//	fn_0069a170_Object.h: the virtuals called on the object fn_0040c28c answers; original file
//	unknown.

#ifndef fn_0069a170_Object_h
#define fn_0069a170_Object_h 1

// HYPOTHESIS: the object fn_0040c28c answers is polymorphic and its second virtual returns a byte;
// its class is not known. The other slots' types are guesses from their calls.
class fn_0069a170_Object
{
public:
	virtual void vfunction1();
	virtual unsigned char vfunction2();
	virtual void vfunction3();    // +0x08
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();    // +0x24
	virtual void vfunction11();
	virtual void vfunction12();
	virtual unsigned char vfunction13( int id );    // +0x30
};

#endif	// fn_0069a170_Object_h
