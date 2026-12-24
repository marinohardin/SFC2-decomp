//	nAsyncCharacterProcedures__tGetFleetData.h
//
#if !defined( nAsyncCharacterProcedures__tGetFleetData_h )
#define nAsyncCharacterProcedures__tGetFleetData_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetFleetData : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetFleetData();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetFleetDataRequest field_48;

	public:
		tGetFleetData();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_005962bc( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x10.
		void fn_00596392( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
