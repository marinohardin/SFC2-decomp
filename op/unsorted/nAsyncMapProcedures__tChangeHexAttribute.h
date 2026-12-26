//	nAsyncMapProcedures__tChangeHexAttribute.h
//
//	Name from the exe's RTTI, vftable 0x007b3c9c. The constructor is 0x005a9b56, the destructor
//	0x005a9c35.
//
#if !defined( nAsyncMapProcedures__tChangeHexAttribute_h )
#define nAsyncMapProcedures__tChangeHexAttribute_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"

class tMetaMapHex;

namespace nAsyncMapProcedures { class tChangeHexAttribute : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the map controller; the map relay (0x005c1574) passes its member at +0xd4.
		tChangeHexAttribute( void* ctlr );
		virtual ~tChangeHexAttribute();
		// HYPOTHESIS: the callbacks for the messages the constructor registers, 13, 14 and 15.
		void fn_005a9c70( const nDataStore::tBuffer* buffer );
		void fn_005a9de7( const nDataStore::tBuffer* buffer );
		void fn_005a9fe1( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: applies the change to the hex; the first argument is the request's second number.
		void fn_005aa099( long param_1, const nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad& change, tMetaMapHex& hex );

	protected:
		void* field_44;
		nStoredProcedureArguments::tRequestChangeHexAttribute field_48;
	};
}

#endif
