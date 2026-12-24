// nAsyncMissionProcedures::tClearMissionSetting, shared by its unit file and
// unsorted/nAsyncMissionProcedures__tClearMissionSetting.cpp.
// Name from the exe's RTTI (.?AVtClearMissionSetting@nAsyncMissionProcedures@@).

#if !defined( nAsyncMissionProcedures__tClearMissionSetting_h )
#define nAsyncMissionProcedures__tClearMissionSetting_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMissionProcedures { class tClearMissionSetting : public nSwitch::tAsyncProcedure
	{
	public:
		tClearMissionSetting( void* ctlr );		// STARFLEETOP 0x0057ac8a
		virtual ~tClearMissionSetting();

		void fn_0057ad45( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor leaves +0x44 alone and stores its argument at +0x48.
		int32 field_44;
		void* fCtlr;
	};
}

#endif
