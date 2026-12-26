#ifndef fn_00616000_Error_h
#define fn_00616000_Error_h 1

// HYPOTHESIS: the thrown type and its context argument are unknown; the owner class is unknown.
// The context's constructor (0x00619a20) zeroes three longs and a byte.
class fn_00619a20_Context
{
public:
	fn_00619a20_Context();
	long fA;
	long fB;
	long fC;
	char fD;
};

#include "unsorted/fn_00619af0_owner.h"

// HYPOTHESIS: its constructor (0x00619b10) calls a base constructor and sets vtable 0x007b65f0.
class fn_00616000_Error : public fn_00619af0_owner
{
public:
	fn_00616000_Error( const char* pName, const fn_00619a20_Context& context );
	fn_00616000_Error( const fn_00616000_Error& other );
	virtual ~fn_00616000_Error();
	// The base's what(), slot 1.
	const char* v1() { return what(); }
	char fData[0x10];
};

#endif	// fn_00616000_Error_h
