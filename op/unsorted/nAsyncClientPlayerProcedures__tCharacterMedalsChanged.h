//	nAsyncClientPlayerProcedures__tCharacterMedalsChanged.h
//
#if !defined( nAsyncClientPlayerProcedures__tCharacterMedalsChanged_h )
#define nAsyncClientPlayerProcedures__tCharacterMedalsChanged_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterMedalsChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterMedalsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterMedalsChanged();
		tCharacterMedalsChanged();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 8 and 9.
		void fn_005fd15b( const nDataStore::tBuffer* pBuffer );
		void fn_005fd2b0( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
