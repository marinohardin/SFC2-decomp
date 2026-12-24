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

// FUNCTION: STARFLEETOP 0x006211d0
tVolume tgDir::mGetParentVol( void )
{
	return f_04;
}

// FUNCTION: STARFLEETOP 0x00621210
tDir tgDir::mGetParentDir( void )
{
	return f_14;
}
