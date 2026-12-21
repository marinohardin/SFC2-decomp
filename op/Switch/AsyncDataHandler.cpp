#include "Switch/AsyncDataHandler.h"
#include "Common/SmartPtr.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"

// MATCH-ONLY: the SDK AccessPointer.h locks fAccess before dereferencing.
template< typename T, typename Guard >
inline T& tAccessPointer<T, Guard>::operator*()
{
	tOptex::tGuard lock( &fAccess );
	return *fPointer;
}

// HYPOTHESIS: the 0x78-byte procedure entry allocated at 0x0071b1b2.
// Its constructor starts at 0x007197c0. The last argument is reference
// counted but the concrete type is not recovered.
namespace nSwitch { class tObject_007197c0
	{
	public:
		tObject_007197c0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object );

		int16 fn_0071a460();
		void fn_00719f30();
		void fn_00719ca0();

		tOptex field_00;
		int8u field_14[0x64];
	};

	// The calls at 0x0071adab and 0x0071adb6 use the same tImpl receiver.
	// HYPOTHESIS: +0x20 guards the current procedures (the assertion at
	// 0x0071b36c names pCurProcedures), +0x38 the IDs available for reuse.
	class tAsyncDataHandler::tImpl
	{
	public:
		typedef tSingleAccessWrapper< std::vector<tObject_007197c0*> > tProcedures;
		void fn_0071afa0( nSwitch::tObject_007197c0* procedure );
		int16 fn_0071b150( int32u arg, tConstSmartPtr<tRefCount> object );
		tObject_007197c0* fn_0071b2e0( int16 id );

		int8u field_00[0x20];
		tProcedures field_20;
		tSingleAccessWrapper< std::vector<int16> > field_38;
		int8u field_50[4];
	};
}

// FUNCTION: STARFLEETOP 0x0071afa0
void nSwitch::tAsyncDataHandler::tImpl::fn_0071afa0( nSwitch::tObject_007197c0* procedure )
{
	int16 id = procedure->fn_0071a460();
	if ( id != 0 )
	{
		procedure->field_00.Leave();
		procedure->fn_00719f30();
		procedure->fn_00719ca0();
		field_38.Lock()->push_back( id );
	}
}

// FUNCTION: STARFLEETOP 0x0071b150
int16 nSwitch::tAsyncDataHandler::tImpl::fn_0071b150( int32u arg, tConstSmartPtr<tRefCount> object )
{
	tProcedures::iPtr pCurProcedures = field_20.Lock();
	int16 id = pCurProcedures->size() + 1;
	pCurProcedures->push_back( new tObject_007197c0( arg, id, object ) );
	pCurProcedures.Done();
	return id;
}

// FUNCTION: STARFLEETOP 0x0071b2e0
nSwitch::tObject_007197c0* nSwitch::tAsyncDataHandler::tImpl::fn_0071b2e0( int16 id )
{
	if ( id == 0 )
		return NULL;

	int16 index = id - 1;
	tProcedures::iPtr pCurProcedures = field_20.Lock();
	validate( index < pCurProcedures->size() );
	tObject_007197c0* procedure = (*pCurProcedures)[ index ];
	pCurProcedures.Done();
	procedure->field_00.Enter();
	return procedure;
}
