//	nAsyncMapProcedures__tAssignCombatDamagePrestige.h
//
//	Name from the exe's RTTI, vftable 0x007b3c44. The constructor is 0x005a8e41, the destructor
//	0x005a8f20.
//
#if !defined( nAsyncMapProcedures__tAssignCombatDamagePrestige_h )
#define nAsyncMapProcedures__tAssignCombatDamagePrestige_h

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"

namespace nAsyncMapProcedures { class tAssignCombatDamagePrestige : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the map controller; the map relay (0x005c17c7) passes its member at +0xd4.
		tAssignCombatDamagePrestige( void* ctlr );
		virtual ~tAssignCombatDamagePrestige();
		// HYPOTHESIS: the callbacks for the messages the constructor registers, 22, 23 and 24.
		void fn_005a8f5b( const nDataStore::tBuffer* buffer );
		void fn_005a905f( const nDataStore::tBuffer* buffer );
		void fn_005a93df( const nDataStore::tBuffer* buffer );

	protected:
		void* field_44;
		nDatabase::tID field_48;
	};
}

#endif
