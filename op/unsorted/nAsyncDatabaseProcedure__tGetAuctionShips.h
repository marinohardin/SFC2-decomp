//	nAsyncDatabaseProcedure__tGetAuctionShips.h
//
//	Name from the exe's RTTI (.?AVtGetAuctionShips@nAsyncDatabaseProcedure@@), vftable 0x007b28e0. The constructor is 0x0056ad6c;
//	0x00575e95 allocates 0x48 bytes for one.
//	The symbol table calls the constructor a destructor; it calls the base's constructor
//	(0x00574499) and registers one callback.
//
#if !defined( nAsyncDatabaseProcedure__tGetAuctionShips_h )
#define nAsyncDatabaseProcedure__tGetAuctionShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure { class tGetAuctionShips : public tAsyncDatabaseProcedure
	{
	public:
		tGetAuctionShips( tAsyncDatabase* pAsyncDatabase );
		virtual ~tGetAuctionShips();

	protected:
		void fn_0056ae26( const nDataStore::tBuffer* pBuffer );
	};
}

typedef char nAsyncDatabaseProcedure_tGetAuctionShips_size_is_0x48[ sizeof( nAsyncDatabaseProcedure::tGetAuctionShips ) == 0x48 ? 1 : -1 ];

#endif
