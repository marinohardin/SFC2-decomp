//	nAsyncTimeProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncTimeProcedures@@), vftable 0x007b43bc. The constructor is 0x005c5fc0;
//	0x005c6996 allocates 0x4c bytes for one.
//
#if !defined( nAsyncTimeProcedures__tTurnBreak_h )
#define nAsyncTimeProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncTimeProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tTurnBreak( void* relay );
		// The destructor stores no vtable pointer, as only VC6's implicit destructor does, so
		// the class declares none.
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tTurnBreak* scalar_deleting_destructor( unsigned char flags );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 1 and 2.
		void fn_005c60e8( const nDataStore::tBuffer* buffer );
		void fn_005c61fe( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		// The address 0x005d2d7e returns.
		tSmartPtr<nSwitch::tAddress> field_48;
	};
}

typedef char nAsyncTimeProcedures_tTurnBreak_size_is_0x4c[ sizeof( nAsyncTimeProcedures::tTurnBreak ) == 0x4c ? 1 : -1 ];

#endif
