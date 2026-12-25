//	nAsyncCharacterProcedures__tCreateCharacter.h
//
#if !defined( nAsyncCharacterProcedures__tCreateCharacter_h )
#define nAsyncCharacterProcedures__tCreateCharacter_h

#include <string>

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI. HYPOTHESIS: the constructor's parameters, as in tConnectPlayer.
namespace nAsyncCharacterProcedures { class tCreateCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		tCreateCharacter( void* relay, void* ctlr );	// 0x00593477
		virtual ~tCreateCharacter();	// 0x005936c9
		// HYPOTHESIS: members of this class: 0x005943cb calls 0x0059415a, which lies in the
		// class's own file, on its own object, and reads the pointer at +0x48. The parameter and
		// return types are what 0x005943cb shows.
		int32 fn_0059415a( const std::string& param_1 );
		int32 fn_005943cb( int32 param_1 );

	protected:
		// HYPOTHESIS: the types, as in tConnectPlayer: the relay and the controller.
		void* field_44;
		void* field_48;
		// HYPOTHESIS: the rest of the 0x3e0 bytes 0x0059ab26 allocates.
		int8u field_4c[0x3e0 - 0x4c];
	};
}

#endif
