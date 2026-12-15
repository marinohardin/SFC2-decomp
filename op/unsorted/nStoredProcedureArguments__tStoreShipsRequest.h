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

namespace nStoredProcedureArguments
{

class tStoreShipsRequest : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	tStoreShipsRequest();
	virtual ~tStoreShipsRequest();
	// 0x0055ab3a: the base's StreamOut, +0x18 through 0x0053e8db, then +0x28 through the
	// tStreamable operator; 0x0055ab65 reads them back with 0x0053e950 and the tStreamable
	// operator after the base's slot 2.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

protected:
	// HYPOTHESIS: a 0x10-byte container (the size of a std::vector) that the helpers above
	// stream; its element type is not recovered (the symbol table's lead for 0x0053e950 is a
	// vector of tShip).
	int8u field_18[0x10];
	// HYPOTHESIS: a 0x10-byte streamable; the type is not recovered.
	nDatabase::tID field_28;
};

}

typedef char nStoredProcedureArguments_tStoreShipsRequest_size_is_0x38[ sizeof( nStoredProcedureArguments::tStoreShipsRequest ) == 0x38 ? 1 : -1 ];

#endif
