#if !defined( AsyncDatabaseProcedure_Init_h )
#define AsyncDatabaseProcedure_Init_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

// Name from the exe's symbol table; members are those the constructor uses.
namespace nAsyncDatabaseProcedure { class tInit : public tAsyncDatabaseProcedure
	{
	public:
		tInit( tAsyncDatabase* pDB, void* relay );
		virtual ~tInit();

	protected:
		void fn_00573f6d( const nDataStore::tBuffer* pBuffer );

		// HYPOTHESIS: the constructor's relay, which it validates; its class is not recovered.
		void* field_48;
	};
}

#endif
