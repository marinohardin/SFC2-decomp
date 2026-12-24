//	nStoredProcedureArguments__tAllMetaMapHexesStore.h
//
//	Names from the exe's RTTI: the request that stores every hex of the meta map, and its response.
//
#if !defined( nStoredProcedureArguments__tAllMetaMapHexesStore_h )
#define nStoredProcedureArguments__tAllMetaMapHexesStore_h

#include <vector>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaMapHex.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names the class; the constructor zeroes a vector at +0x18, which the
	// stream functions (0x0054b377, 0x0054b396) read and write as a vector of tMetaMapHex.
	class tAllMetaMapHexesStore : public nSwitch::tRequestWithResponse
	{
	public:
		class tAllMetaMapHexesStoreResponse;

		tAllMetaMapHexesStore();
		tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::vector<tMetaMapHex> m_18;
	};

};

// HYPOTHESIS: RTTI names the class; the callback 0x005ad450 builds one of tResponse's own size,
// with the vftable 0x007b25c4, and destroys it through tResponse's destructor.
namespace nStoredProcedureArguments { class tAllMetaMapHexesStore::tAllMetaMapHexesStoreResponse : public nSwitch::tResponse
	{
	public:
		tAllMetaMapHexesStoreResponse() : nSwitch::tResponse( 0 ) {}
	};
}

#endif
