//	unsorted/nStoredProcedureArguments__tRequestAssignShip.h
//
//	Name from the exe's RTTI (.?AVtRequestAssignShip@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tRequestAssignShip_h )
#define nStoredProcedureArguments__tRequestAssignShip_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tRequestAssignShip : public nSwitch::tRequestWithResponse
	{
	public:
		class tRequestAssignShipResponse;

		tRequestAssignShip();
		// HYPOTHESIS: the meaning of the arguments after the reply address is not recovered.
		tRequestAssignShip( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, int32u param_4, int32u param_5, int32u param_6, bool param_7 );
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

// Name from the exe's RTTI, vftable 0x007b318c. The callback 0x005a10fb builds one on the stack
// inline and destroys it through the base's destructor.
namespace nStoredProcedureArguments { class tRequestAssignShip::tRequestAssignShipResponse : public nSwitch::tResponse
	{
	public:
		// HYPOTHESIS: inline, passing 0 to the base.
		tRequestAssignShipResponse() : nSwitch::tResponse( 0 ) {}
		// HYPOTHESIS: its own stream functions, as the other responses have.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
	};

}

#endif
