//	fn_00610860_Object.h: the object at +0xbc of fn_0060f950_Object, which takes message numbers.

#ifndef fn_00610860_Object_h
#define fn_00610860_Object_h 1

#include <windows.h>

class fn_0060f640_str;
class fn_00612a20_class;

// HYPOTHESIS: the object at +0xbc; its slots 1 to 3 take a message number, the first also a player
// (0x00615520, 0x0061a6f0, 0x0061b050), the second a name, a number and an id (0x0061a6f0).
class fn_00610860_Object
{
public:
	virtual void v0();
	virtual void v1( int message, fn_00612a20_class* player );
	virtual void v2( int message, fn_0060f640_str* name, unsigned long number, const GUID* id );
	virtual void v3( int message );
};

#endif	// fn_00610860_Object_h
