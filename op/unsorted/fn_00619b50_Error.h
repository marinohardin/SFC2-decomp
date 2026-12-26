//	fn_00619b50_Error.h: the error classes with vtables 0x007b6618 and 0x007b660c.

#ifndef fn_00619b50_Error_h
#define fn_00619b50_Error_h 1

#include "unsorted/fn_00619af0_owner.h"

// HYPOTHESIS: a sibling error class with vtable 0x007b6618; its thrower is unknown.
class fn_00619b30_Error : public fn_00619af0_owner
{
public:
	fn_00619b30_Error( const char* pName, const fn_00619a20_Context& context );
};

// HYPOTHESIS: an error class derived from fn_00619b30_Error, vtable 0x007b660c, with no name in the exe.
class fn_00619b50_Error : public fn_00619b30_Error
{
public:
	fn_00619b50_Error( const char* pName, const fn_00619a20_Context& context );
	fn_00619b50_Error( const fn_00619b50_Error& other );
	virtual ~fn_00619b50_Error();
	// HYPOTHESIS: the thrown object is 0x1c bytes (0x00611770); as fn_00616000_Error's.
	char fData[0x10];
};

#endif	// fn_00619b50_Error_h
