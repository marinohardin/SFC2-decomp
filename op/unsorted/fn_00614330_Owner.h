//	fn_00614330_Owner.h: the class of the global at 0x00c3b62c.

#ifndef fn_00614330_Owner_h
#define fn_00614330_Owner_h

// HYPOTHESIS: the global at 0x00c3b62c; 0x00614330 returns a value kept once in +0x154.
// 0x0060f950 makes the one object: 0x20 bytes, constructed by 0x00614300.
class fn_00614330_Owner
{
public:
	fn_00614330_Owner();	// 0x00614300
	virtual ~fn_00614330_Owner();	// slot 0: 0x00610000 deletes the global through it
	long fn_00614330();
	void fn_006143c0( int a, int b, int c );	// HYPOTHESIS: the types are from 0x006118a0's pushes only

	char pad04[0x1c];
};
extern fn_00614330_Owner* g_00c3b62c;

#endif // fn_00614330_Owner_h
