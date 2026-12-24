//	nAsyncClientNewsProcedure__tNewsFlash.h
//
//	nAsyncClientNewsProcedure::tNewsFlash, the metaclient's procedure for a news flash. Its
//	functions are in AsyncClientNewsProcedure_NewsFlash.cpp and
//	unsorted/nAsyncClientNewsProcedure__tNewsFlash.cpp.
//
//	Name from the exe's RTTI (.?AVtNewsFlash@nAsyncClientNewsProcedure@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b4c64 replaces only the destructor (slot 0,
//	0x005dc881); the destructor 0x005dc89d sets the vtable and calls tAsyncProcedure's, so the
//	class adds no member: 0x44 bytes, as the class recovery says.

#if !defined( nAsyncClientNewsProcedure__tNewsFlash_h )
#define nAsyncClientNewsProcedure__tNewsFlash_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientNewsProcedure { class tNewsFlash : public nSwitch::tAsyncProcedure
	{
	public:
		tNewsFlash();
		virtual ~tNewsFlash();

		// HYPOTHESIS: the callback registered for the news flash message (the RTTI names a
		// tMemberCallback<tNewsFlash,const nDataStore::tBuffer*>).
		void fn_005dc8a8( const nDataStore::tBuffer* buffer );
	};
}

typedef char nAsyncClientNewsProcedure_tNewsFlash_size_is_0x44[ sizeof( nAsyncClientNewsProcedure::tNewsFlash ) == 0x44 ? 1 : -1 ];

#endif
