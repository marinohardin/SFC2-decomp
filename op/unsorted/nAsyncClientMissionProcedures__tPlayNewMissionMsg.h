//	nAsyncClientMissionProcedures__tPlayNewMissionMsg.h
//
#if !defined( nAsyncClientMissionProcedures__tPlayNewMissionMsg_h )
#define nAsyncClientMissionProcedures__tPlayNewMissionMsg_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI.
	class tPlayNewMissionMsg : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPlayNewMissionMsg();
		// The parameter names are from the validate() texts; their types are not known.
		tPlayNewMissionMsg( void* relay, void* ctrl );
		// HYPOTHESIS: the callback for the message the constructor registers, 3.
		void fn_005ec24f( const nDataStore::tBuffer* buffer );

	protected:
		void* field_44;
		void* field_48;
	};

};

#endif
