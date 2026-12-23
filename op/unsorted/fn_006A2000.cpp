// Unit:      unsorted/fn_006A2000.cpp
// Functions: 0x006a2b20 to 0x006a2db0, 7 in op/UNITS.tsv

#include "dmp3d/common/stream_basicfile.h"

// FUNCTION: STARFLEETOP 0x006a2db0
unsigned char tStream_BasicFile::mSetPos( unsigned long position )
{
	return mFile->mSeekSet( position );
}
