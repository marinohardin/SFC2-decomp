//	tDirIterParent.cpp: the parent a directory iterator cookie resolves to. The original file is
//	not known.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"

#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x0061ba80
tDirIterParent::tDirIterParent()
{
}

// FUNCTION: STARFLEETOP 0x00620980
int32u tDirIterParent::mAdd( tDir dir )
{
	fDirs.add( dir );
	return 1;
}
