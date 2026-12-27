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
	virtual void vfunction5( char *name );    // +0x10
	virtual void vfunction6( char *title );    // +0x14
	virtual int vfunction7();    // +0x18
	virtual int vfunction8();    // +0x1c
	virtual void vfunction9();
	virtual void vfunction10();    // +0x24
	virtual int vfunction11();    // +0x28
	virtual int vfunction12();    // +0x2c
	virtual unsigned char vfunction13( int id );    // +0x30
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual bool vfunction19( char *commandLine );    // +0x48
	virtual bool vfunction20();    // +0x4c
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual bool vfunction24();    // +0x5c
	virtual int vfunction25();    // +0x60
};

#endif	// fn_0069a170_Object_h
