//	nAsyncMissionProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncMissionProcedures@@), vftable 0x007b3044.
//	The constructor is 0x0057bbb4; 0x0058642c allocates 0x54 bytes for one.
//
#if !defined( nAsyncMissionProcedures__tInitialize_h )
#define nAsyncMissionProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMissionProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter names are from the validate texts; their types are not known.
		tInitialize( void* ctlr, void* relay );
		virtual ~tInitialize();
		// HYPOTHESIS: the callbacks for the three messages the constructor registers, 0 to 2.
		void fn_0057bd39( const nDataStore::tBuffer* buffer );
		void fn_0057be22( const nDataStore::tBuffer* buffer );
		void fn_0057be8d( const nDataStore::tBuffer* buffer );
	protected:
		void* field_44;
		void* field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		// HYPOTHESIS: a member the constructor does not set; the size is from the allocation.
		int32 field_50;
	};
}

typedef char nAsyncMissionProcedures_tInitialize_size_is_0x54[ sizeof( nAsyncMissionProcedures::tInitialize ) == 0x54 ? 1 : -1 ];

#endif
