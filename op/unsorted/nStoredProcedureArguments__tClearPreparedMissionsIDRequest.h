//	nStoredProcedureArguments__tClearPreparedMissionsIDRequest.h
//
//	Name from the exe's RTTI (.?AVtClearPreparedMissionsIDRequest@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tClearPreparedMissionsIDRequest_h )
#define nStoredProcedureArguments__tClearPreparedMissionsIDRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tClearPreparedMissionsIDRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tClearPreparedMissionsIDRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
	};

}

#endif
