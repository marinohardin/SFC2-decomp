#include "unsorted/nAsyncSecurityProcedures__tInitialize.h"

#include "unsorted/fn_005d01da_owner.h"

using namespace nAsyncSecurityProcedures;

// FUNCTION: STARFLEETOP 0x005cf909
void nAsyncSecurityProcedures::tInitialize::fn_005cf909( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();
	( (fn_005d01da_owner*)field_48 )->fn_005d004c();
	( (fn_005d01da_owner*)field_48 )->fn_005d01da();
}

// FUNCTION: STARFLEETOP 0x005cf925
void tInitialize::vfunction5()
{
	fpMyRelay->vfunction7();
}
