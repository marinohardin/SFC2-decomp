//	tStoresState__tFighterInfo.h: tStoresState::tFighterInfo, a fighter entry of the stores.
// Evidence:  class (RTTI .?AVtFighterInfo@tStoresState@@, base nDataStore::tStreamable, vtable
//            0x0079e0f4; original file unknown)

#ifndef tStoresState__tFighterInfo_h
#define tStoresState__tFighterInfo_h 1

#include <string>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: RTTI names the class; its three slots are those of nDataStore::tStreamable. The
// member names and types come from the stream operators StreamOut and StreamIn call.
// Constructors 0x004510de (the default one), 0x00451176 and 0x00452e16 (RTTI rows); the
// last one is the copy constructor, as its callers use it.
class tStoresState::tFighterInfo : public nDataStore::tStreamable
{
public:
	tFighterInfo();
	// HYPOTHESIS: the parameter names; the types are those of the members they initialise.
	tFighterInfo( const std::string& name, int32u count );
	tFighterInfo( const tFighterInfo& other );	// 0x00452e16

	// No destructor is declared: 0x0045113f stores no vtable, as VC6's implicit one; the
	// deleting destructor 0x00451123 calls it.


	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	std::string m0c;
	int32u m1c;
};

// HYPOTHESIS: 0x20, the end of the last member the stream functions reach.
typedef char tStoresState_tFighterInfo_size_is_0x20[ sizeof( tStoresState::tFighterInfo ) == 0x20 ? 1 : -1 ];

#include <vector>
#include "unsorted/tPoliticalTensionMatrix.h"

// Defined in unsorted/fn_0045275F.cpp (0x0045275f).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// MATCH-ONLY: the original's is the library's own destructor. Its body is the one at 0x0045275f,
// which the linker shares between vectors of 0x20-byte elements with a virtual destructor and
// which is claimed under the political tension vector's name; the cast calls it by that name.
typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector > fn_0045275f_type;
template<> inline std::vector< tStoresState::tFighterInfo >::~vector()
{
	( (fn_0045275f_type *)this )->fn_0045275f_type::~fn_0045275f_type();
}

#endif	// tStoresState__tFighterInfo_h
