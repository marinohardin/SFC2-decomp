//	nAsyncSecurityProcedures__tInitialize.h
//
//	The security initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncSecurityProcedures__tInitialize_h )
#define nAsyncSecurityProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the relay the security initialize procedure is built with; only the virtual its
// slot 4 override calls, slot 7, is known. It returns an address by value, as the map
// initialize procedure's relay does (unsorted/fn_005e5bd7_class.h). Its class name is not
// recovered.
class fn_005cf925_class
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual tSmartPtr<tObject_005d3679> vfunction7();
};

// Name from the exe's RTTI (.?AVtInitialize@nAsyncSecurityProcedures@@).
namespace nAsyncSecurityProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The linker folded this with the identical slot 4 overrides of other initialize
		// procedures (their vtables point here); this is the copy the security one's unit holds.
		virtual void vfunction5();

		// HYPOTHESIS: the second parameter's type; the constructor only stores it.
		tInitialize( fn_005cf925_class* pMyRelay, void* param_2 );
		// The callback the constructor registers.
		void fn_005cf909( const nDataStore::tBuffer* pBuffer );
	protected:
		fn_005cf925_class* fpMyRelay;
		void* field_48;
	};
}

#endif
