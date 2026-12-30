//	nAsyncClientMissionProcedures__tReceiveMissionLists.h
//
#if !defined( nAsyncClientMissionProcedures__tReceiveMissionLists_h )
#define nAsyncClientMissionProcedures__tReceiveMissionLists_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI.
	class tReceiveMissionLists : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tReceiveMissionLists();
		// HYPOTHESIS: the parameter's type is not known.
		tReceiveMissionLists( void* relay );
		// HYPOTHESIS: the callback for the message the constructor registers, 4.
		void fn_005ec703( const nDataStore::tBuffer* buffer );

	protected:
		// The names are from the validate() texts; the types are not known. The panel is what
		// tPanelMgr::dc_GetMissionPanel returns.
		void* fpMetaClientMissionPanel;
		void* fpMissionRelayC;
	};

};

#endif
