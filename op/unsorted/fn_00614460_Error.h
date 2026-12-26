//	fn_00614460_Error.h: the error thrown with a failing DirectPlay result (0x00614460).

#ifndef fn_00614460_Error_h
#define fn_00614460_Error_h 1

#include "unsorted/fn_00616000_Error.h"	// fn_00619a20_Context
#include "unsorted/fn_00619b50_Error.h"

// HYPOTHESIS: thrown with the failing result; its constructor is 0x00614460.
class fn_00614460_Error : public fn_00619b50_Error
{
public:
	fn_00614460_Error( long hr, const char* pName, const fn_00619a20_Context& context );
	fn_00614460_Error( const fn_00614460_Error& other );
	virtual ~fn_00614460_Error();
	// The base's what(), slot 1.
	const char* v1() { return what(); }
	long fResult;
};

#endif	// fn_00614460_Error_h
