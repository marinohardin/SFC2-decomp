// Unit:      unsorted/fn_005F16D3.cpp
// Functions: 0x005f16d3 to 0x005f16d3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"

class tSecurityRelayC;
namespace nSwitch { class tAsyncProcedure; }

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member. It calls tCallback's destructor, the body the original keeps
// for this class's own.
// FUNCTION: STARFLEETOP 0x005f16d3
template<> tMemberCallback<tSecurityRelayC, nSwitch::tAsyncProcedure**>* tMemberCallback<tSecurityRelayC, nSwitch::tAsyncProcedure**>::scalar_deleting_destructor( unsigned char flags )
{
	this->tCallback<nSwitch::tAsyncProcedure**>::~tCallback<nSwitch::tAsyncProcedure**>();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
