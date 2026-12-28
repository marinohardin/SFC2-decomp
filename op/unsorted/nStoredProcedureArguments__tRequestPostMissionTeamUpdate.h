//	nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h
//
//	Name from the exe's RTTI (.?AVtRequestPostMissionTeamUpdate@nStoredProcedureArguments@@),
//	vftable 0x007b1d8c. The copy constructor (0x0059f653) is in unsorted/fn_0059F000.cpp.
//
#if !defined( nStoredProcedureArguments__tRequestPostMissionTeamUpdate_h )
#define nStoredProcedureArguments__tRequestPostMissionTeamUpdate_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tShip.h"
#include "unsorted/nSwitch__tAddress.h"
#include <utility>
#include <vector>

struct fn_0059f5fc_elem;

// Layout from the constructors (0x0055e63c, 0x0055e6ef, 0x0059f653) and the destructor
// 0x0055e750. HYPOTHESIS: the member types: +0x18 and +0x3c get the vftables of tID (0x00798244)
// and tCompressedPosition (0x007b084c); +0x2c is copied by vector<tShip>'s copy constructor.
// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tRequestPostMissionTeamUpdate : public nSwitch::tRequestWithResponse
{
public:
	tRequestPostMissionTeamUpdate();
	// HYPOTHESIS: the last argument's type and meaning.
	tRequestPostMissionTeamUpdate( const nDatabase::tID& param_1, bool param_2, const std::vector<tShip>& param_3, const tCompressedPosition& param_4, int32 param_5 );
	// HYPOTHESIS: the original's copy constructor is the compiler's; written out here to claim it.
	tRequestPostMissionTeamUpdate( const tRequestPostMissionTeamUpdate& copy );
	// MATCH-ONLY: 0x0059f5fc assigns the members on a stand-in for this class.
	friend struct ::fn_0059f5fc_elem;
	virtual ~tRequestPostMissionTeamUpdate();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

protected:
	// HYPOTHESIS: one member, a std::pair of a tID and a bool: 0x0055e63c stores the bool before the
	// unwind state that counts the tID as built, which two separate members do not give.
	// MATCH-ONLY: the pair is seen only by the unit that sets the switch; the copy constructor and the
	// assignment in unsorted/fn_0059F000.cpp still name its halves as two members, at the same offsets.
#ifdef TEAM_UPDATE_REQUEST_PAIR_MEMBER
	std::pair< nDatabase::tID, bool > field_18p;
#else
	nDatabase::tID field_18;
	bool field_28;
#endif
	std::vector<tShip> field_2c;
	tCompressedPosition field_3c;
	int32 field_50;
};

};

// HYPOTHESIS: 0x54, the end of the last member the constructors write; no allocation confirms it.
typedef char nStoredProcedureArguments_tRequestPostMissionTeamUpdate_size_is_0x54[ sizeof( nStoredProcedureArguments::tRequestPostMissionTeamUpdate ) == 0x54 ? 1 : -1 ];

#endif
