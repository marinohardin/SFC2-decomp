#if !defined( fn_00595d6a_object_h )
#define fn_00595d6a_object_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

// HYPOTHESIS: an asynchronous procedure with a request at +0x50; its class is unknown.
class fn_00595d6a_object : public nSwitch::tAsyncProcedure
{
public:
	void fn_00595d6a( const nDataStore::tBuffer* pBuffer );

	int8u field_44[0x50 - 0x44];
	nStoredProcedureArguments::tGetCharactersRequest field_50;
};

#endif
