// Unit:      unsorted/fn_00637000.cpp

#include "Common/BaseTypes.h"
#include "unsorted/tSafeArray.h"
#include "Tiger/taudiopriority.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

class tSession;
class tFSSession;
class tDir;
class twDir;

#include "Tiger/tFSSession.h"
#include "Tiger/tgfsys.h"
#include "Tiger/tCountMap.h"

// FUNCTION: STARFLEETOP 0x00637570
template<> tCountMap<tDir,twDir,std::less<tDir> > &tValueCountMap<tDir,twDir,std::less<tDir> >::mResolve( tDir &key )
{
	return fMaps[key.fCookie & 0xff];
}
