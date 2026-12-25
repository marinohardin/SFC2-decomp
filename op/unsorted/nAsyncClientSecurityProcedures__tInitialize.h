//	unsorted/nAsyncClientSecurityProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncClientSecurityProcedures@@), vftable 0x007b60e4.
//	The constructor is 0x0060649a, the destructor 0x00606596.

#if !defined( nAsyncClientSecurityProcedures__tInitialize_h )
#define nAsyncClientSecurityProcedures__tInitialize_h

#include <string>
#include "Switch/AsyncProcedure.h"
#include "unsorted/tVerification.h"

namespace nAsyncClientSecurityProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter is the relay, as the other tInitialize procedures'.
		tInitialize( void* relay );
		virtual ~tInitialize();
		// HYPOTHESIS: the callbacks for the three messages the constructor registers, 0 to 2.
		void fn_006065e3( const nDataStore::tBuffer* buffer );
		void fn_0060668e( const nDataStore::tBuffer* buffer );
		void fn_0060690e( const nDataStore::tBuffer* buffer );
		void fn_006069d2();

	protected:
		void* field_44;
		tVerification field_48;
		std::string field_46c;
	};
}

#endif
