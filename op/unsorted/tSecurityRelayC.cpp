#include <string>
#include "Common/DataStore/Streamable.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/tRelay.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"

// Name from the exe's RTTI (.?AVtDisconnectAuthenticatedClient@nStoredProcedureArguments@@).
// HYPOTHESIS: size 0x1c from the local in tSecurityRelayC's destructor, and the constructor's
// argument is the string that destructor passes it.
namespace nStoredProcedureArguments { class tDisconnectAuthenticatedClient : public nDataStore::tStreamable
	{
	public:
		tDisconnectAuthenticatedClient( const std::string& name );
		virtual ~tDisconnectAuthenticatedClient();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		int8u field_0c[0x10];
	};
};

// The SDK's inline destructor, which the original expands in the destructor below.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

class tSecurityRelayC : public tRelay
{
public:
	virtual ~tSecurityRelayC();

protected:
	// +0xd0: not recovered.
	int32u		field_d0;
	// +0xd4: destroyed by the destructor.
	std::string	field_d4;
};

// FUNCTION: STARFLEETOP 0x00606d26
// FUNCTION: STARFLEETOP 0x00606d42
tSecurityRelayC::~tSecurityRelayC()
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tDisconnectAuthenticatedClient request( ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a92f() );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( fn_005d27f1()->fn_005d34d7().Get(), 4, &request );
}
