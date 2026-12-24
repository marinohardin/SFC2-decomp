//	nAsyncCharacterProcedures__tAwardMedal.h
//
//	Name from the exe's RTTI (.?AVtAwardMedal@nAsyncCharacterProcedures@@), vftable 0x007b33e4. The constructor is 0x0059178d;
//	0x0059af50 allocates 0x58 bytes for one.
//
#if !defined( nAsyncCharacterProcedures__tAwardMedal_h )
#define nAsyncCharacterProcedures__tAwardMedal_h

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"

namespace nAsyncCharacterProcedures { class tAwardMedal : public nSwitch::tAsyncProcedure
	{
	public:
		tAwardMedal();
		virtual ~tAwardMedal();
		// HYPOTHESIS: the callbacks the constructor registers for messages 13, 14 and 15.
		void fn_0059189f( const nDataStore::tBuffer* buffer );
		void fn_005919b0( const nDataStore::tBuffer* buffer );
		void fn_00591b65( const nDataStore::tBuffer* buffer );

	protected:
		nDatabase::tID field_44;
		// Not set by the constructor. HYPOTHESIS: the type.
		int32 field_54;
	};
}

typedef char nAsyncCharacterProcedures_tAwardMedal_size_is_0x58[ sizeof( nAsyncCharacterProcedures::tAwardMedal ) == 0x58 ? 1 : -1 ];

#endif
