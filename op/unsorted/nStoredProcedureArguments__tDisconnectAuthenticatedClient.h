//	nStoredProcedureArguments__tDisconnectAuthenticatedClient.h: the arguments of the
//	DisconnectAuthenticatedClient stored procedure.
// Evidence:  class (RTTI; original file unknown)

#ifndef nStoredProcedureArguments__tDisconnectAuthenticatedClient_h
#define nStoredProcedureArguments__tDisconnectAuthenticatedClient_h 1

#include <string>
#include "Common/DataStore/Streamable.h"

// Name from the exe's RTTI (.?AVtDisconnectAuthenticatedClient@nStoredProcedureArguments@@),
// base nDataStore::tStreamable, vtable 0x007b1e64 (slots 1 and 2 are StreamOut 0x0055f7b4 and
// StreamIn 0x0055f7c4, each passing +0xc to a string reader or writer).
// HYPOTHESIS: size 0x1c from the local in tSecurityRelayC's destructor; the member at +0xc is
// the std::string the constructor 0x0055f71d takes.
namespace nStoredProcedureArguments { class tDisconnectAuthenticatedClient; }

// Defined by its qualified name: nAsyncSecurityProcedures declares a class of the same name.
class nStoredProcedureArguments::tDisconnectAuthenticatedClient : public nDataStore::tStreamable
	{
	public:
		tDisconnectAuthenticatedClient();
		tDisconnectAuthenticatedClient( const std::string& name );
		virtual ~tDisconnectAuthenticatedClient();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tDisconnectAuthenticatedClient* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		std::string field_0c;
	};

typedef char tDisconnectAuthenticatedClient_size_is_0x1c[sizeof(nStoredProcedureArguments::tDisconnectAuthenticatedClient) == 0x1c ? 1 : -1];

#endif	// nStoredProcedureArguments__tDisconnectAuthenticatedClient_h
