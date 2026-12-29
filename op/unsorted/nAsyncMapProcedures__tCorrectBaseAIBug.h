//	nAsyncMapProcedures__tCorrectBaseAIBug.h
//
//	Name from the exe's RTTI (.?AVtCorrectBaseAIBug@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3cf4; scalar deleting destructor 0x005aa6e6,
//	destructor 0x005aa702.
//
#if !defined( nAsyncMapProcedures__tCorrectBaseAIBug_h )
#define nAsyncMapProcedures__tCorrectBaseAIBug_h

#include "Switch/AsyncProcedure.h"

class tMapRelayS;

namespace nAsyncMapProcedures { class tCorrectBaseAIBug : public nSwitch::tAsyncProcedure
	{
	public:
		// The constructor, 0x005aa5dd (unsorted/nAsyncMapProcedures__tCorrectBaseAIBug_005AA5DD.cpp).
		// HYPOTHESIS: the map relay (0x005c195f) passes itself and its member at +0xd4.
		tCorrectBaseAIBug( tMapRelayS* relay, void* ctlr );
		virtual ~tCorrectBaseAIBug();

		// The callbacks the constructor registers for the messages 0x1d, 0x1e, 0x1f and 0x21;
		// the one for 0x20 is fn_005aaca2.
		void fn_005aa70d( const nDataStore::tBuffer* buffer );
		void fn_005aa7e8( const nDataStore::tBuffer* buffer );
		void fn_005aabeb( const nDataStore::tBuffer* buffer );
		void fn_005aadda( const nDataStore::tBuffer* buffer );

		// HYPOTHESIS: a message handler of this class: it uses tAsyncProcedure's members, lies
		// beside this class's functions and logs "Fix BaseAIBug: ...".
		void fn_005aaca2( const nDataStore::tBuffer* buffer );

		// Called by the callback for message 0x1f; asks for the map's description.
		void fn_005aac18();

	protected:
		tMapRelayS* field_44;
		void* field_48;
	};
}

#endif
