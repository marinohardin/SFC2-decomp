#include "dmp3d/common/texBmp.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tZipInfoMgr.h"

tBasicFile *_NewBasicFileZip( tZipInfoMgr *zipInfoMgr );

#include "unsorted/tTexBmpZip.h"
// The class is in unsorted/tTexBmpZip.h; empty lines keep the line numbers.







#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040c7db
void fn_0040c7db()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0040c7e7
tBasicFile *tTexBmpZip::vfunction1( void )
{
	tZipInfoMgr *zip = field_144;
	// HYPOTHESIS: field_10c of tZipInfoMgr is protected; read through its offset.
	if ( zip == 0 || *(long *)((char *)zip + 0x10c) != 1 )
		return tBasicFile::mNewBasicFile();
	return _NewBasicFileZip( zip );
}
