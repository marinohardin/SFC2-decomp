//	unsorted/nStoredProcedureArguments__tRequestAssignShip.h
//
//	Name from the exe's RTTI (.?AVtRequestAssignShip@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tRequestAssignShip_h )
#define nStoredProcedureArguments__tRequestAssignShip_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tRequestAssignShip : public nSwitch::tRequestWithResponse
	{
	public:
		tRequestAssignShip();
		virtual ~tRequestAssignShip();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
		// HYPOTHESIS: the names and types; three 4-byte values the original passes as integers
		// (through 0x00535919 and 0x00535998, which the linker shares), then a bool.
		int32u field_28;
		int32u field_2c;
		int32u field_30;
		bool field_34;
	};

}

#endif
