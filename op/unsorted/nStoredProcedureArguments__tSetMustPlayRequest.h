//	nStoredProcedureArguments__tSetMustPlayRequest.h
//
//	The functions of this class are in unsorted/nStoredProcedureArguments__tSetMustPlayRequest.cpp.
//
#if !defined( nStoredProcedureArguments__tSetMustPlayRequest_h )
#define nStoredProcedureArguments__tSetMustPlayRequest_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tSetMustPlayRequest : public nDataStore::tStreamable
	{
	public:
		tSetMustPlayRequest();
		// HYPOTHESIS: the meaning of the arguments.
		tSetMustPlayRequest( nDatabase::tID param_1, bool param_2 );
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
		bool field_1c;
	};
}

#endif
