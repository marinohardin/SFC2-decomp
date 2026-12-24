//	nAsyncScoreProcedures__tPlaceBase.h
#if !defined( nAsyncScoreProcedures__tPlaceBase_h )
#define nAsyncScoreProcedures__tPlaceBase_h

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

namespace nAsyncScoreProcedures
{

	// Name from the exe's RTTI (.?AVtPlaceBase@nAsyncScoreProcedures@@).
	class tPlaceBase : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tPlaceBase( void* relay );
		virtual ~tPlaceBase();

	protected:
		int8u field_44[0x4];
		nDatabase::tID field_48;
		nDatabase::tID field_58;
		int8u field_68[0x8];
		nStoredProcedureArguments::tMetaMapHexRequest field_70;
	};

}

#endif
