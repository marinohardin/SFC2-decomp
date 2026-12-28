//	fn_00610860_Object.h: the object at +0xbc of fn_0060f950_Object, which takes message numbers.

#ifndef fn_00610860_Object_h
#define fn_00610860_Object_h 1

// HYPOTHESIS: the object at +0xbc; only two slots are known: 3 takes a message number, and 1 a
// message number and the message's data (0x00615520).
class fn_00610860_Object
{
public:
	virtual void v0();
	virtual void v1( int message, void* data );
	virtual void v2();
	virtual void v3( int message );
};

#endif	// fn_00610860_Object_h
