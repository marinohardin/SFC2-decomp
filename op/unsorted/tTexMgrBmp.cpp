#include "unsorted/tTexMgrBmp.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tZipInfoMgr.h"

tBasicFile *_NewBasicFileZip( tZipInfoMgr *zipInfoMgr );

// FUNCTION: STARFLEETOP 0x006a0460
tBasicFile *tTexMgrBmp::vfunction1( void )
{
	tZipInfoMgr *zip = field_148;
	// HYPOTHESIS: field_10c of tZipInfoMgr is protected; read through its offset.
	if ( zip == 0 || *(long *)((char *)zip + 0x10c) != 1 )
		return tBasicFile::mNewBasicFile();
	return _NewBasicFileZip( zip );
}
