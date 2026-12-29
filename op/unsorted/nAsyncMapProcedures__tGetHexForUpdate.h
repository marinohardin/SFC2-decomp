//	nAsyncMapProcedures__tGetHexForUpdate.h
//
//	Name from the exe's RTTI, vftable 0x007b3dfc. The constructor is 0x005abdc0
//	(unsorted/nAsyncMapProcedures__tGetHexForUpdate_005ABDC0.cpp), the destructor 0x005abe85.
//
#if !defined( nAsyncMapProcedures__tGetHexForUpdate_h )
#define nAsyncMapProcedures__tGetHexForUpdate_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

namespace nAsyncMapProcedures { class tGetHexForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		tGetHexForUpdate();
		virtual ~tGetHexForUpdate();
		// The callbacks the constructor registers for the messages 11 and 12.
		void fn_005abeeb( const nDataStore::tBuffer* buffer );
		void fn_005abfaa( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tMetaMapHexRequest field_48;
	};
}

#endif
