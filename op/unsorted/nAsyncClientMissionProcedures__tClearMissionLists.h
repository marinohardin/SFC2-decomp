//	nAsyncClientMissionProcedures__tClearMissionLists.h
//
//	Name from the exe's RTTI, vftable 0x007b52bc. The constructor is 0x005eb87b; scalar deleting
//	destructor 0x005eb8db, destructor 0x005eb8f7.
//
#if !defined( nAsyncClientMissionProcedures__tClearMissionLists_h )
#define nAsyncClientMissionProcedures__tClearMissionLists_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures { class tClearMissionLists : public nSwitch::tAsyncProcedure
	{
	public:
		tClearMissionLists();
		virtual ~tClearMissionLists();
		// HYPOTHESIS: the callback for the message the constructor registers, 5.
		void fn_005eb902( const nDataStore::tBuffer* buffer );
	};
}

#endif
