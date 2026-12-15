//	fn_0056C000.cpp
//
//	The destructor of nAsyncDatabaseProcedure::tAsyncDatabaseSingle (RTTI).

#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// FUNCTION: STARFLEETOP 0x0056c127
// FUNCTION: STARFLEETOP 0x0056c143
nAsyncDatabaseProcedure::tAsyncDatabaseSingle::~tAsyncDatabaseSingle()
{
	if( fField20 && fField1C )
	{
		fn_00576475()->Save( fField08 );
	}
	fn_00576475()->CloseCurDB();
}
