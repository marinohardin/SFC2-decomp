//	nStoredProcedureArguments__tAwardMedal.h
//
//	Name from the exe's RTTI. The members are in unsorted/nStoredProcedureArguments__tAwardMedal.cpp.
//
#if !defined( nStoredProcedureArguments__tAwardMedal_h )
#define nStoredProcedureArguments__tAwardMedal_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tAwardMedal : public nDataStore::tStreamable
	{
	public:
		tAwardMedal();
		// HYPOTHESIS: the parameter names and the second argument's type.
		tAwardMedal( const nDatabase::tID& id, int32 param_2 );
		virtual ~tAwardMedal();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
		int32 field_1c;
	};
}

#endif
