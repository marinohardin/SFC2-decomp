//	nStoredProcedureArguments__tRequestRemoveBase.h
//
//	Name from the exe's RTTI. The members are in unsorted/nStoredProcedureArguments__tRequestRemoveBase.cpp.
//
#if !defined( nStoredProcedureArguments__tRequestRemoveBase_h )
#define nStoredProcedureArguments__tRequestRemoveBase_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/tCompressedPosition.h"

// HYPOTHESIS: the member names and types; +0x20 and +0x24 are 4-byte integers as pushed by
// StreamOut, unsigned as the reader StreamIn calls takes them.
namespace nStoredProcedureArguments { class tRequestRemoveBase : public nDataStore::tStreamable
	{
	public:
		tRequestRemoveBase();
		tRequestRemoveBase( const tCompressedPosition& position, int32u param_2, int32u param_3 );
		virtual ~tRequestRemoveBase();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		tCompressedPosition field_0c;
		int32u field_20;
		int32u field_24;
	};
}

#endif
