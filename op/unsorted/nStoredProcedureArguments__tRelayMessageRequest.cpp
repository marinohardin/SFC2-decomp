//	unsorted/nStoredProcedureArguments__tRelayMessageRequest.cpp
//
//	The relay message request, with tMetaMessage's copy constructor next to it.

#include "unsorted/tMetaMessage.h"

// Name from the exe's RTTI. It holds the relayed message at +0x0c, after its tStreamable base.
namespace nStoredProcedureArguments { class tRelayMessageRequest : public nDataStore::tStreamable
	{
	public:
		tRelayMessageRequest();
		tRelayMessageRequest( const tMetaMessage& message );
		virtual ~tRelayMessageRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: the name is not recovered.
		tMetaMessage field_0c;
	};
};

// FUNCTION: STARFLEETOP 0x0055f4d4
nStoredProcedureArguments::tRelayMessageRequest::tRelayMessageRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055f529
nStoredProcedureArguments::tRelayMessageRequest::tRelayMessageRequest( const tMetaMessage& message )
	: field_0c( message )
{
}

// FUNCTION: STARFLEETOP 0x0055f567
// HYPOTHESIS: the copy constructor (it copies the string with assign( other, 0, npos )).
tMetaMessage::tMetaMessage( const tMetaMessage& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_1c( other.field_1c ), field_2c( other.field_2c ), field_30( other.field_30 ), field_34( other.field_34 )
{
}

// FUNCTION: STARFLEETOP 0x0055f664
nStoredProcedureArguments::tRelayMessageRequest::~tRelayMessageRequest()
{
}
