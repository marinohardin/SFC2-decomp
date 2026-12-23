//	nStoredProcedureArguments__tStoreShipsRequest.h
//
//	Name from the exe's RTTI (.?AVtStoreShipsRequest@nStoredProcedureArguments@@), whose base
//	is nSwitch::tRequestWithResponse. Vftable 0x007b1c0c: the scalar deleting destructor
//	0x0055aa3e, StreamOut 0x0055ab3a, StreamIn 0x0055ab65, then the base's slots.
//	Constructors 0x0055a9f2 and 0x0055aa9e, destructor 0x0055aa5a.
//
#if !defined( nStoredProcedureArguments__tStoreShipsRequest_h )
#define nStoredProcedureArguments__tStoreShipsRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tShip.h"
#include <vector>

namespace nStoredProcedureArguments
{

class tStoreShipsRequest : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	class tStoreShipsResponse;

	tStoreShipsRequest();
	// HYPOTHESIS: the names. 0x0055aa9e (ret 0x28) hands its first two arguments to the base
	// constructor 0x00716370 and copies the vector and the tID, both passed by value, into
	// +0x18 and +0x28; it destroys both arguments at its end.
	tStoreShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, std::vector<tShip> param_3, nDatabase::tID param_4 );
	virtual ~tStoreShipsRequest();
	// 0x0055ab3a: the base's StreamOut, +0x18 through 0x0053e8db, then +0x28 through the
	// tStreamable operator; 0x0055ab65 reads them back with 0x0053e950 and the tStreamable
	// operator after the base's slot 2.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

protected:
	// The helpers above stream tTeamMissionCompleteResults's vector of tShip at +0x20, whose
	// type its exact copy constructor 0x0053d27e confirms; the symbol table names 0x0053e950
	// the operator>> of that vector.
	std::vector<tShip> field_18;
	// HYPOTHESIS: a 0x10-byte streamable; the type is not recovered.
	nDatabase::tID field_28;
};

}

typedef char nStoredProcedureArguments_tStoreShipsRequest_size_is_0x38[ sizeof( nStoredProcedureArguments::tStoreShipsRequest ) == 0x38 ? 1 : -1 ];

#endif
