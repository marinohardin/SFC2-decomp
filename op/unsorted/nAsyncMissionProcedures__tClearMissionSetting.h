//	nAsyncMissionProcedures__tClearMissionSetting.h
//
//	nAsyncMissionProcedures::tClearMissionSetting, a procedure of the mission server. Name from the exe's RTTI, vftable
//	0x007b2fec. The constructor is 0x0057ac8a; scalar deleting destructor 0x0057ad1e, destructor
//	0x0057ad3a.
//
#if !defined( nAsyncMissionProcedures__tClearMissionSetting_h )
#define nAsyncMissionProcedures__tClearMissionSetting_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMissionProcedures { class tClearMissionSetting : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tClearMissionSetting( void* relay );
		virtual ~tClearMissionSetting();

	protected:
		// HYPOTHESIS: the constructor does not set it; what it holds is not known.
		void* field_44;
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_48;
	};
}

#endif
