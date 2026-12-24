//	nAsyncCharacterProcedures__tGetCharacterShipIDs.h
//
#if !defined( nAsyncCharacterProcedures__tGetCharacterShipIDs_h )
#define nAsyncCharacterProcedures__tGetCharacterShipIDs_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterShipIDs();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterShipIDsRequest field_48;

	public:
		tGetCharacterShipIDs();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_005959e2( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x12.
		void fn_00595ab8( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
