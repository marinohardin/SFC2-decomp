//	fn_00610860_Object.h: the object at +0xbc of fn_0060f950_Object, which takes message numbers.

#ifndef fn_00610860_Object_h
#define fn_00610860_Object_h 1

// HYPOTHESIS: the object at +0xbc; only its slot 3 is known, which takes a message number.
class fn_00610860_Object
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3( int message );
};

#endif	// fn_00610860_Object_h
