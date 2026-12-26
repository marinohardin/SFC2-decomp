//	fn_00614330_Owner.h: the class of the global at 0x00c3b62c.

#ifndef fn_00614330_Owner_h
#define fn_00614330_Owner_h

// HYPOTHESIS: the global at 0x00c3b62c; 0x00614330 returns a value kept once in +0x154.
// 0x0060f950 makes the one object: 0x20 bytes, constructed by 0x00614300.
class fn_00614330_Owner
{
public:
	fn_00614330_Owner();	// 0x00614300
	long fn_00614330();

	char pad00[0x20];
};
extern fn_00614330_Owner* g_00c3b62c;

#endif // fn_00614330_Owner_h
