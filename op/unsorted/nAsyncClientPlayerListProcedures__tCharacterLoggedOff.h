//	unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h
//
//	nAsyncClientPlayerListProcedures::tCharacterLoggedOff, the metaclient player list's procedure
//	for a character that logged off. Its functions are in unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff_00601983.cpp and
//	unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.cpp.
//
//	Name from the exe's RTTI (.?AVtCharacterLoggedOff@nAsyncClientPlayerListProcedures@@, derived
//	from nSwitch::tAsyncProcedure). Its vtable 0x007b5dac replaces only the destructor (slot 0,
//	0x0060195c); the destructor 0x00601978 sets the vtable and calls tAsyncProcedure's, so its
//	member has no destructor.

#if !defined( nAsyncClientPlayerListProcedures__tCharacterLoggedOff_h )
#define nAsyncClientPlayerListProcedures__tCharacterLoggedOff_h

#include "Switch/AsyncProcedure.h"

class tMetaClientPlayerListPanel;

namespace nAsyncClientPlayerListProcedures { class tCharacterLoggedOff; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncClientPlayerListProcedures::tCharacterLoggedOff : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the constructor takes the owner and keeps it at +0x44.
		tCharacterLoggedOff( void* relay );
		virtual ~tCharacterLoggedOff();

		// HYPOTHESIS: the callback for the character logged off message.
		void fn_00601983( const nDataStore::tBuffer* buffer );

	protected:
		// +0x44: the panel 0x00601983 hands the character to.
		tMetaClientPlayerListPanel* field_44;
	};

// 0x48 bytes, as the class recovery says.
typedef char nAsyncClientPlayerListProcedures_tCharacterLoggedOff_size_is_0x48[ sizeof( nAsyncClientPlayerListProcedures::tCharacterLoggedOff ) == 0x48 ? 1 : -1 ];

#endif
