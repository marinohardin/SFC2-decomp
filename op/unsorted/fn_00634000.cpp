//	Functions of the page at 0x00634000 with no unit evidence.

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tFSSession.h"
#include "unsorted/tQueue.h"

// FUNCTION: STARFLEETOP 0x00634ea0
tPath tgPath::mCookie( tPath &cookie )
{
	f_44 = cookie;
	return f_44;
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instances of the lists'
// destructor (0x00634ef0, 0x00634f20, 0x00634f50), claimed in unsorted/tQueue.h. Not a function of
// the original.
#pragma inline_depth( 0 )
void fn_emit_tQueueList_dtors()
{
	tQueueList<tVolume>	volumes;
	tQueueList<tDir>	dirs;
	tQueueList<tPath>	paths;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00634f80
twDir::twDir( const tString &name, tVolume volume, tDir parent ): tgDir( name, volume, parent )
{
	mMakeFullPath();
	f_64 = f_24 + f_8c;
}
