//	fn_0040a5f5_Object.h: the object 0x0040a5f5 is called on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0040a5f5_Object_h
#define fn_0040a5f5_Object_h 1

// HYPOTHESIS: the class of 0x0040a5f5 is unknown; it is the object slot 78 (offset 0x138) returns.
class fn_0040a5f5_Object
{
public:
	void fn_0040a5f5( int a );

	char m_pad0[0xf0];
	int field_0xf0;	// HYPOTHESIS: a count; 0x004509ac adds the shuttle bay's to it.
	char m_padf4[0xfc - 0xf4];
	int field_0xfc;
	int field_0x100;	// HYPOTHESIS: a count, as the two above; 0x004466ba reads its low byte.
};

#endif	// fn_0040a5f5_Object_h
