//	nAsyncClientMissionProcedures__tHostNewMissionMsg.h
//
//	nAsyncClientMissionProcedures::tHostNewMissionMsg, a procedure of the mission client.
//
#if !defined( nAsyncClientMissionProcedures__tHostNewMissionMsg_h )
#define nAsyncClientMissionProcedures__tHostNewMissionMsg_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. The constructor, the destructor and the callback are declared;
	// the names of the other members are not recovered.
	class tHostNewMissionMsg : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: two pointers; their types are not recovered.
		tHostNewMissionMsg( void* param_1, void* param_2 );
		virtual ~tHostNewMissionMsg();

		// The callback the constructor registers.
		void fn_005ebfbe( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
		void* field_48;
	};

};

#endif
