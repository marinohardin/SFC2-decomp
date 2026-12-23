#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// MATCH-ONLY: makes VC6 emit mRemove (STARFLEETOP 0x00621680, 0x00621820, 0x00621940), claimed on
// its definition in Tiger/tCountMap.h, in this unit; its caller is tFSSession::~tFSSession in
// Tiger/tgfsys.cpp.
template class tCookieManager<tVolume,twVolume>;
template class tCookieManager<tDir,twDir>;
template class tCookieManager<tPath,twPath>;

// FUNCTION: STARFLEETOP 0x00622500
tgVolume::tgVolume(): f_34( 0 )
{
}
