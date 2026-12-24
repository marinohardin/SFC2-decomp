//	nAsyncClientMissionProcedures__tReadyToPlayResponseMsg.h
//
#if !defined( nAsyncClientMissionProcedures__tReadyToPlayResponseMsg_h )
#define nAsyncClientMissionProcedures__tReadyToPlayResponseMsg_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI.
	class tReadyToPlayResponseMsg : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tReadyToPlayResponseMsg();
		// The parameter names are from the validate() texts; their types are not known.
		tReadyToPlayResponseMsg( void* relay, void* ctrl );
		// HYPOTHESIS: the callback for the message the constructor registers, 6.
		void fn_005ec491( const nDataStore::tBuffer* buffer );

	protected:
		void* field_44;
		void* field_48;
	};

};

#endif
