//	nAsyncDatabaseProcedure__tCloseBids.h
//
//	Name from the exe's RTTI (.?AVtCloseBids@nAsyncDatabaseProcedure@@), vftable 0x007b28b4. The constructor is 0x0056a91b;
//	0x00575f1b allocates 0x48 bytes for one.
//	The symbol table calls the constructor a destructor; it calls the base's constructor
//	(0x00574499) and registers one callback.
//
#if !defined( nAsyncDatabaseProcedure__tCloseBids_h )
#define nAsyncDatabaseProcedure__tCloseBids_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure { class tCloseBids : public tAsyncDatabaseProcedure
	{
	public:
		tCloseBids( tAsyncDatabase* pAsyncDatabase );
		virtual ~tCloseBids();

	protected:
		void fn_0056a9d5( const nDataStore::tBuffer* pBuffer );
	};
}

typedef char nAsyncDatabaseProcedure_tCloseBids_size_is_0x48[ sizeof( nAsyncDatabaseProcedure::tCloseBids ) == 0x48 ? 1 : -1 ];

#endif
