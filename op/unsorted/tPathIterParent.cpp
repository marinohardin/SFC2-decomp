//	tPathIterParent.cpp: functions of tPathIterParent. The original file is not known.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"

#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x00620cf0
tPath tPathIterParent::mFirst( void )
{
	return fPaths.first();
}
