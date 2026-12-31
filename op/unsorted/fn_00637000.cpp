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
#include "Tiger/tstring.h"
#include <map>

// The library's _Buynode of a map keyed by tString, which the original holds out of line.
// FUNCTION: STARFLEETOP 0x006373b0
template<> std::map<tString, int, less_ss>::_Imp::_Nodeptr std::map<tString, int, less_ss>::_Imp::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// FUNCTION: STARFLEETOP 0x00637570
template<> tCountMap<tDir,twDir,std::less<tDir> > &tValueCountMap<tDir,twDir,std::less<tDir> >::mResolve( tDir &key )
{
	return fMaps[key.fCookie & 0xff];
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Buynode above. Not a function of
// the original.
struct fn_006373b0_use : public std::map<tString, int, less_ss>::_Imp { void use(); };
#pragma inline_depth( 0 )
void fn_006373b0_use::use() { _Buynode( 0, 0 ); }
#pragma inline_depth()
