//	nAsyncMapProcedures__tUpdateHex.h
//
//	Name from the exe's RTTI, vftable 0x007b4170. The constructor is 0x005b4a0b
//	(Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_UpdateHex.cpp), the destructor
//	0x005b4b04.
//
#if !defined( nAsyncMapProcedures__tUpdateHex_h )
#define nAsyncMapProcedures__tUpdateHex_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"

namespace nAsyncMapProcedures { class tUpdateHex : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the map controller; the map relay (0x005c1531) passes its member at +0xd4.
		tUpdateHex( void* ctlr );
		virtual ~tUpdateHex();
		// The callbacks the constructor registers for the messages 12 and 13.
		void fn_005b4b6a( const nDataStore::tBuffer* buffer );
		void fn_005b4c29( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tMetaMapHexUpdateRequest field_48;
		// The name is the constructor's assertion text.
		void* fpMapCtlrS;
	};
}

#endif
