#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tResponse.h"

#include "unsorted/tMetaClientPlayerListPanel.h"










#include "unsorted/tAddItem.h"
// The class is in unsorted/tAddItem.h; empty lines keep the line numbers.







// HYPOTHESIS: the response of the get client character request (constructor 0x00553c24); no
// header yet. Base tResponse (0x10 bytes) followed by a tAddItem at +0x10.
class tGetClientCharacterResponse : public nSwitch::tResponse
{
public:
	tGetClientCharacterResponse();

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	int32 fn_0058c2e1();

	tAddItem	field_10;
};

class tCharacterInfoProcedure : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the callback for a client character message.
	void fn_00601ca9( const nDataStore::tBuffer* buffer );

protected:
	tMetaClientPlayerListPanel* field_44;
};

// FUNCTION: STARFLEETOP 0x00601ca9
void tCharacterInfoProcedure::fn_00601ca9( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	field_44->fn_00603aac( response.fn_0058c2e1() );
}
