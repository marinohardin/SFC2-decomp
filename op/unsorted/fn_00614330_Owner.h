//	fn_00614330_Owner.h: the class of the global at 0x00c3b62c.

#ifndef fn_00614330_Owner_h
#define fn_00614330_Owner_h

// HYPOTHESIS: the global at 0x00c3b62c; 0x00614330 returns a value kept once in +0x154.
// 0x0060f950 makes the one object: 0x20 bytes, constructed by 0x00614300.
// HYPOTHESIS: a base without a virtual table, whose inline constructor runs before the derived
// class stores its own table, as the order of 0x00614300's stores suggests.
struct fn_00614330_Owner_base
{
	fn_00614330_Owner_base() : field_08( 0 ), field_0c( false ) {}

	char	pad04[4];
	int		field_08;
	bool	field_0c;
};

class fn_00614330_Owner : public fn_00614330_Owner_base
{
public:
	fn_00614330_Owner();	// 0x00614300
	virtual ~fn_00614330_Owner();	// slot 0: 0x00610000 deletes the global through it
	long fn_00614330();
	long fn_00614380();
	void fn_006143a0( long a );	// HYPOTHESIS: the type is from 0x0061b050's push only
	void fn_006143c0( int a, int b, int c );	// HYPOTHESIS: the types are from 0x006118a0's pushes only

	// HYPOTHESIS: a timer: +0x10 holds the performance counter's frequency.
	struct { unsigned long low; long high; }	field_10;	// a LARGE_INTEGER, without windows.h
	char			pad18[0x20 - 0x18];	// the object is 0x20 bytes
};
extern fn_00614330_Owner* g_00c3b62c;

#endif // fn_00614330_Owner_h
