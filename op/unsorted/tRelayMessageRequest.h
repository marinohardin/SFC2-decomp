//	unsorted/tRelayMessageRequest.h

#if !defined( tRelayMessageRequest_h )
#define tRelayMessageRequest_h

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

#endif
