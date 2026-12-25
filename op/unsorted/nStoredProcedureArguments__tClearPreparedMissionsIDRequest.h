//	nStoredProcedureArguments__tClearPreparedMissionsIDRequest.h
//
//	Name from the exe's RTTI (.?AVtClearPreparedMissionsIDRequest@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tClearPreparedMissionsIDRequest_h )
#define nStoredProcedureArguments__tClearPreparedMissionsIDRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tClearPreparedMissionsIDRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tClearPreparedMissionsIDRequest();

		class tClearPreparedMissionsIDResponse;

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
	};

}

// The response; the name is the exe's RTTI. Its destructor is the implicit one: 0x00560784 calls
// the base's directly.
namespace nStoredProcedureArguments { class tClearPreparedMissionsIDRequest::tClearPreparedMissionsIDResponse : public nSwitch::tResponse
	{
	public:
		tClearPreparedMissionsIDResponse();
	};

}

#endif
