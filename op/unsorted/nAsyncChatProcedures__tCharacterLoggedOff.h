//	unsorted/nAsyncChatProcedures__tCharacterLoggedOff.h
//
//	nAsyncChatProcedures::tCharacterLoggedOff, the chat server's procedure for a character that
//	logged off. Its functions are in unsorted/nAsyncChatProcedures__tCharacterLoggedOff.cpp.
//
//	Name from the exe's RTTI (.?AVtCharacterLoggedOff@nAsyncChatProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b4468 replaces only the destructor (slot 0,
//	0x005c8126); the destructor 0x005c8142 sets the vtable and calls tAsyncProcedure's, so no
//	member has a destructor.

#if !defined( nAsyncChatProcedures__tCharacterLoggedOff_h )
#define nAsyncChatProcedures__tCharacterLoggedOff_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncChatProcedures { class tCharacterLoggedOff; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncChatProcedures::tCharacterLoggedOff : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter's type follows field_44, which it sets.
		tCharacterLoggedOff( int32u param_1 );
		virtual ~tCharacterLoggedOff();

		// HYPOTHESIS: the callbacks for the messages the constructor registers, 5 and 6.
		void fn_005c814d( const nDataStore::tBuffer* buffer );
		void fn_005c82ae( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: one word, from the class recovery's size; not recovered.
		int32u field_44;
	};

// HYPOTHESIS: 0x48 bytes, the class recovery's estimate.
typedef char nAsyncChatProcedures_tCharacterLoggedOff_size_is_0x48[ sizeof( nAsyncChatProcedures::tCharacterLoggedOff ) == 0x48 ? 1 : -1 ];

#endif
