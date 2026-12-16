//	nAsyncClientMapProcedures__tRequestLogonInformation.h
//
//	Name from the exe's RTTI (.?AVtRequestLogonInformation@nAsyncClientMapProcedures@@), whose
//	base is nSwitch::tAsyncProcedure. Vftable 0x007b4f2c; scalar deleting destructor
//	0x005e0faa, destructor 0x005e0fc6.
//
#if !defined( nAsyncClientMapProcedures__tRequestLogonInformation_h )
#define nAsyncClientMapProcedures__tRequestLogonInformation_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure owns at +0x48; its class is not identified. The
// destructor (0x005e0fc6) deletes it through slot 1 of its vftable, so slot 0 is another
// virtual.
class fn_005e0fc6_owned
{
public:
	virtual void vfunction0();
	virtual ~fn_005e0fc6_owned();
};

namespace nAsyncClientMapProcedures { class tRequestLogonInformation : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestLogonInformation();

		// HYPOTHESIS: the procedure's start, slot 5 as in the map initialize procedure.
		virtual void vfunction5();

	protected:
		int8u field_44[0x4];
		fn_005e0fc6_owned* field_48;
	};
}

// HYPOTHESIS: the size; the destructor reaches +0x48, nothing past it is recovered.
typedef char nAsyncClientMapProcedures_tRequestLogonInformation_size_is_0x4c[ sizeof( nAsyncClientMapProcedures::tRequestLogonInformation ) == 0x4c ? 1 : -1 ];

#endif
