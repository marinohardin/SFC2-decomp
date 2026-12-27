//	fn_0060b3f4_Object.h: the object 0x0060b3f4 creates and returns.

#ifndef fn_0060b3f4_Object_h
#define fn_0060b3f4_Object_h 1

// HYPOTHESIS: an unnamed 8-byte class; its constructor is 0x006f23c0, its destructor 0x006f2560.
class fn_006f23c0_object {
public:
	fn_006f23c0_object(int, int, int);
	~fn_006f23c0_object();

	char m_00[8];
};

// HYPOTHESIS: the object 0x0060b3f4 returns, updated through 0x005d80e0.
class fn_0060b3f4_Object {
public:
	fn_0060b3f4_Object();	// 0x0060b45e
	void fn_005d80e0();
	void fn_0060b47b();
	void fn_0060b4c1();

	fn_006f23c0_object *field_00;	// HYPOTHESIS: the factory allocates four bytes
};

fn_0060b3f4_Object *fn_0060b3f4();

#endif	// fn_0060b3f4_Object_h
