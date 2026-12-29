//	nAsyncClientMapProcedures__tUpdateFleetIcons.h
//
//	Name from the exe's RTTI (.?AVtUpdateFleetIcons@nAsyncClientMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4f8c; scalar deleting destructor 0x005e1876,
//	destructor 0x005e1892.
//
#if !defined( nAsyncClientMapProcedures__tUpdateFleetIcons_h )
#define nAsyncClientMapProcedures__tUpdateFleetIcons_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tUpdateFleetIcons : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter's type; the constructor 0x005e17e5 only stores it.
		tUpdateFleetIcons( void* param_1 );
		virtual ~tUpdateFleetIcons();

		// HYPOTHESIS: the callback registered for the fleet icon message (the RTTI names a
		// tMemberCallback<tUpdateFleetIcons,const nDataStore::tBuffer*>).
		void fn_005e189d( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: the callback for the second message the constructor registers, 7.
		void fn_005e19f2( const nDataStore::tBuffer* buffer );
		int fn_005e1b24( int param_1 );

	protected:
		// HYPOTHESIS: the type; set from the constructor's parameter.
		void* field_44;
	};
}

// HYPOTHESIS: the size; the constructor's last store is at +0x44.
typedef char nAsyncClientMapProcedures_tUpdateFleetIcons_size_is_0x48[ sizeof( nAsyncClientMapProcedures::tUpdateFleetIcons ) == 0x48 ? 1 : -1 ];

#endif
