//	nAsyncMessengerProcedures__tRelayMessage.h
#if !defined( nAsyncMessengerProcedures__tRelayMessage_h )
#define nAsyncMessengerProcedures__tRelayMessage_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/tMetaMessage.h"

// Name from the exe's RTTI (.?AVtRelayMessage@nAsyncMessengerProcedures@@). HYPOTHESIS: only the
// size the relay allocates and what the constructor and the destructor touch are known.
namespace nAsyncMessengerProcedures { class tRelayMessage : public nSwitch::tAsyncProcedure
	{
	public:
		tRelayMessage();
		virtual ~tRelayMessage();

		// HYPOTHESIS: the callbacks for the messages 2 to 5, which the constructor registers.
		void fn_005ce7f5( const nDataStore::tBuffer* buffer );
		void fn_005ce91d( const nDataStore::tBuffer* buffer );
		void fn_005ceaf3( const nDataStore::tBuffer* buffer );
		void fn_005cec58( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: what 0x005ce7f5 goes on with: the ID of the kept message, or none.
		void fn_005ced4e( const nDatabase::tID& id );
		void fn_005cedec();
		// HYPOTHESIS: goes on with a character's name; 0x005ce91d and 0x005cec58 pass a temporary.
		void fn_005cee85( const std::string& name );

		tMetaMessage field_44;
		// HYPOTHESIS: the type; the constructor clears four bytes.
		int32 field_7c;
	};
}

#endif
