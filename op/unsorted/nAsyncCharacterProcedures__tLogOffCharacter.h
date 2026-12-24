//	nAsyncCharacterProcedures__tLogOffCharacter.h
//
#if !defined( nAsyncCharacterProcedures__tLogOffCharacter_h )
#define nAsyncCharacterProcedures__tLogOffCharacter_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI.
namespace nAsyncCharacterProcedures { class tLogOffCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x00596fed; 0x0059ac6d allocates 0x4c bytes for one.
		// HYPOTHESIS: the parameters' types and names, as in tConnectPlayer.
		tLogOffCharacter( void* relay, void* ctlr );
		virtual ~tLogOffCharacter();

	protected:
		// HYPOTHESIS: the rest of the 0x4c bytes.
		int8u field_44[0x4c - 0x44];
	};
}

#endif
