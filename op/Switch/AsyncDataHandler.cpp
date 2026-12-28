#include "Switch/AsyncDataHandler.h"
#include "Switch/AsyncDataHandlerImpl.h"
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

#include "unsorted/tObject_007197c0.h"
#include "unsorted/nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion.h"










// The compiler's implicit copy constructor of the class's exception.
// FUNCTION: STARFLEETOP 0x0071af70 ??0tAsyncDataHandlerExcpetion@tImpl@tAsyncDataHandler@nSwitch@@QAE@ABV0123@@Z

// MATCH-ONLY: never called; makes VC6 emit the copy constructor above.
void fn_0071af70_use( const nSwitch::tAsyncDataHandler::tImpl::tAsyncDataHandlerExcpetion& source )
{
	throw source;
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
