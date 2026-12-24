//	nAsyncCharacterProcedures__tInitialize.h
//
#if !defined( nAsyncCharacterProcedures__tInitialize_h )
#define nAsyncCharacterProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x005966fd; 0x0059a9e2 allocates 0x4c bytes for one.
		// HYPOTHESIS: the parameters' types and names, as in tConnectPlayer.
		tInitialize( void* relay, void* ctlr );
		virtual ~tInitialize();
		// HYPOTHESIS: a message callback of this class, as 0x0059c6b4 is of the score procedures'
		// tInitialize; it follows this class's destructor in the exe.
		void fn_0059687f( const nDataStore::tBuffer* buffer );
		// The callbacks the constructor registers for messages 1 to 4.
		void fn_00596938( const nDataStore::tBuffer* pBuffer );
		void fn_005969e7( const nDataStore::tBuffer* pBuffer );
		void fn_00596b24( const nDataStore::tBuffer* pBuffer );
		void fn_00596c25( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: the relay; 0x0059687f calls its slot 8.
		void* field_44;
		// HYPOTHESIS: 0x0059687f calls the getter 0x00598e8d on it.
		void* field_48;
	};
}

#endif
