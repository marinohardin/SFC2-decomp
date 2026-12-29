//	nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h
//
//	Name from the exe's RTTI (.?AVtResponse@tMetaMapHexTerrainRequest@nStoredProcedureArguments@@),
//	base nDataStore::tStreamable, vtable 0x007b2f98. Constructor 0x005782f3, destructor
//	0x0057835f, deleting destructor 0x005783c9.
//
#if !defined( nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse_h )
#define nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse_h

#include <stddef.h>
#include "Common/DataStore/Streamable.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_0054dc44_list.h"

// StreamOut and StreamIn (0x0054d96f, 0x0054d9b4) stream, in this order, the object at +0x10
// through its tStreamable at +0x18, the member at +0x140 through 0x0054db6f / 0x0054dbba, and
// the object at +0xe0 through its tStreamable at +0xe8: both objects have the base at offset 8,
// as nDatabase::tDatabaseObject does.
// HYPOTHESIS: the object at +0x10 is a tMetaMapHex, the only database object of its 0xd0 bytes;
// the one at +0xe0 is a tPoliticalTensionMatrix, which the constructor 0x005782f3 builds there;
// the member at +0x140 is a list (0x0054db6f writes the count at +8 of it, then walks the nodes
// from the head at +4 and streams the tStreamable at +8 of each node) whose element class is not
// recovered, so it is fn_0054dc44_list.
namespace nStoredProcedureArguments { class tMetaMapHexTerrainRequest::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		// The destructor 0x0057835f stores no vtable pointer, as only VC6's implicit
		// destructor does, so the class declares none.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		int8u		field_0c[0x4];
		tMetaMapHex	m_10;
		// MATCH-ONLY: the unit that builds and destroys the class sees the two members with their
		// types; the stream functions (unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse_0054D96F.cpp) take them as untyped bytes.
#if defined( TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS )
		tPoliticalTensionMatrix	field_e0;
		fn_0054dc44_list		field_140;	// HYPOTHESIS: the list described above.
#else
		int8u		field_e0[0x60];
		int8u		field_140[0xc];
#endif
	};
};

typedef char tMetaMapHexTerrainRequest_tResponse_field_e0_is_at_0xe0[ offsetof( nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse, field_e0 ) == 0xe0 ? 1 : -1 ];

#endif
