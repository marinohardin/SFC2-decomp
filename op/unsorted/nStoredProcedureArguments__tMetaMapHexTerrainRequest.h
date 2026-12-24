//	nStoredProcedureArguments__tMetaMapHexTerrainRequest.h
//
//	Name from the exe's RTTI (.?AVtMetaMapHexTerrainRequest@nStoredProcedureArguments@@), base
//	nSwitch::tRequestWithResponse, vtable 0x007b105c. Its response is declared in
//	unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h.
//
#if !defined( nStoredProcedureArguments__tMetaMapHexTerrainRequest_h )
#define nStoredProcedureArguments__tMetaMapHexTerrainRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "Common/Database/DatabaseID.h"

// Constructors 0x0054da5f and 0x0054dae7 and destructor 0x0054dab2 (symbol table rows); their
// arguments are not recovered.
// HYPOTHESIS: slots 1 and 2 (0x0054da2d, 0x0054d9f9) call the base's and then stream two longs
// at +0x18 and +0x1c and a tStreamable at +0x20 whose class is not recovered; only the two
// longs are declared, so the size is not checked.
namespace nStoredProcedureArguments { class tMetaMapHexTerrainRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tResponse;

		tMetaMapHexTerrainRequest();
		virtual ~tMetaMapHexTerrainRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );

		long field_18;
		long field_1c;
		// HYPOTHESIS: the constructor (0x0054da5f) builds a tID here.
		nDatabase::tID field_20;
	};
};

#endif
