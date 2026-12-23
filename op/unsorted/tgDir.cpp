#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x006211c0
tString &tgDir::mGetName( void )
{
	return f_24;
}

// The original stores tCookie's vtable where this build stores fn_SessionCookie's, as in
// tVolIterator::mFirst (Tiger/tgfsys.cpp). The instructions otherwise agree.
// FUNCTION: STARFLEETOP 0x00621210
tDir tgDir::mGetParentDir( void )
{
	return f_14;
}
