//	nAsyncClientMapProcedures__tRequestLogonInformation.h
//
//	Name from the exe's RTTI (.?AVtRequestLogonInformation@nAsyncClientMapProcedures@@), whose
//	base is nSwitch::tAsyncProcedure. Vftable 0x007b4f2c; scalar deleting destructor
//	0x005e0faa, destructor 0x005e0fc6.
//
#if !defined( nAsyncClientMapProcedures__tRequestLogonInformation_h )
#define nAsyncClientMapProcedures__tRequestLogonInformation_h

#include "Switch/AsyncProcedure.h"

class fn_005e5bd7_class;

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
		// HYPOTHESIS: the relay, as tMoveResponse's constructor takes it (0x005e0f0d).
		tRequestLogonInformation( fn_005e5bd7_class* relay );
		virtual ~tRequestLogonInformation();

		// HYPOTHESIS: the procedure's start, slot 5 as in the map initialize procedure.
		virtual void vfunction5();

		// HYPOTHESIS: the parameter's name, as in the namespace's other procedures; its type is
		// not known.
		tRequestLogonInformation( void* relay );
		// HYPOTHESIS: the callbacks for the messages the constructor registers, 5 and 6.
		void fn_005e100b( const nDataStore::tBuffer* buffer );
		void fn_005e10a6( const nDataStore::tBuffer* buffer );

	protected:
		void* field_44;
		fn_005e0fc6_owned* field_48;
		// HYPOTHESIS: the types; the constructor (0x005e0f0d) sets both to 0.
		int32 field_4c;
		int32 field_50;
	};
}

// HYPOTHESIS: the size; the constructor's last store is at +0x50.
typedef char nAsyncClientMapProcedures_tRequestLogonInformation_size_is_0x54[ sizeof( nAsyncClientMapProcedures::tRequestLogonInformation ) == 0x54 ? 1 : -1 ];

#endif
