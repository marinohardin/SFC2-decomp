//	fn_00561106_object.h: the database procedure whose constructor is 0x00561106.

#if !defined( fn_00561106_object_h )
#define fn_00561106_object_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

// HYPOTHESIS: a database procedure whose class is not identified; its callback is the function at
// 0x00561192.
class fn_00561106_object : public nAsyncDatabaseProcedure::tAsyncDatabaseProcedure
{
public:
	fn_00561106_object( nAsyncDatabaseProcedure::tAsyncDatabase* pDB );
	virtual ~fn_00561106_object();

protected:
	void fn_00561192( const nDataStore::tBuffer* pBuffer );
};

#endif
