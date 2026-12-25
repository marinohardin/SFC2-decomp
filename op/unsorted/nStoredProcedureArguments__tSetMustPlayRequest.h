//	nStoredProcedureArguments__tSetMustPlayRequest.h
//
//	Name from the exe's RTTI. Its functions are in the unit of the same name.
//
#if !defined( nStoredProcedureArguments__tSetMustPlayRequest_h )
#define nStoredProcedureArguments__tSetMustPlayRequest_h

#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/Streamable.h"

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
