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

// StreamOut and StreamIn (0x0054d96f, 0x0054d9b4) stream, in this order, the object at +0x10
// through its tStreamable at +0x18, the member at +0x140 through 0x0054db6f / 0x0054dbba, and
// the object at +0xe0 through its tStreamable at +0xe8: both objects have the base at offset 8,
// as nDatabase::tDatabaseObject does.
// HYPOTHESIS: the object at +0x10 is a tMetaMapHex, the only database object of its 0xd0 bytes;
// the one at +0xe0 is a database object of 0x60 bytes whose class is not recovered, and the
// member at +0x140 is a std::list (0x0054db6f writes the count at +8 of it, then walks the
// nodes from the head at +4 and streams the tStreamable at +8 of each node) whose element class
// is not recovered, so neither is declared and the size is not checked.
namespace nStoredProcedureArguments { class tMetaMapHexTerrainRequest::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		virtual ~tResponse();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		int8u		field_0c[0x4];
		tMetaMapHex	m_10;
		int8u		field_e0[0x60];
		int8u		field_140[0xc];	// HYPOTHESIS: the std::list described above.
	};
};

typedef char tMetaMapHexTerrainRequest_tResponse_field_e0_is_at_0xe0[ offsetof( nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse, field_e0 ) == 0xe0 ? 1 : -1 ];

#endif
