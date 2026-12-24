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
		virtual ~tRequestAssignShip();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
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
