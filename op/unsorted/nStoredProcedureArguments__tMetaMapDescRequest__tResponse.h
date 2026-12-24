//	nStoredProcedureArguments__tMetaMapDescRequest__tResponse.h
//
//	Name from the exe's RTTI (.?AVtResponse@tMetaMapDescRequest@nStoredProcedureArguments@@),
//	base nDataStore::tStreamable, vtable 0x007b2470: deleting destructor 0x00565366, StreamOut
//	0x0054cc49, StreamIn 0x0054cc64. Destructor 0x00565331.
//
#if !defined( nStoredProcedureArguments__tMetaMapDescRequest__tResponse_h )
#define nStoredProcedureArguments__tMetaMapDescRequest__tResponse_h

#include <stddef.h>
#include "Common/DataStore/Streamable.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"
#include "unsorted/tMetaMapDesc.h"

// StreamOut and StreamIn each stream one object, the one at +0xc, through its tStreamable at
// +0x14 (+8 into it, as in nDatabase::tDatabaseObject), converted with a null check on
// this + 0xc.
// HYPOTHESIS: the object is the tMetaMapDesc the request is named for; no other use confirms its
// class, so the size 0x60 (0xc + tMetaMapDesc's 0x54) rests on it.
namespace nStoredProcedureArguments { class tMetaMapDescRequest::tResponse : public nDataStore::tStreamable
	{
	public:
		// The destructor is the implicit one: 0x005aaca2 destroys a response inline, no vtable stored.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tMetaMapDesc	m_0c;
	};
};

typedef char tMetaMapDescRequest_tResponse_m_0c_is_at_0xc[ offsetof( nStoredProcedureArguments::tMetaMapDescRequest::tResponse, m_0c ) == 0xc ? 1 : -1 ];
// HYPOTHESIS: see above.
typedef char tMetaMapDescRequest_tResponse_size_is_0x60[ sizeof( nStoredProcedureArguments::tMetaMapDescRequest::tResponse ) == 0x60 ? 1 : -1 ];

#endif
