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
#include "unsorted/fn_00719a70_optex.h"
#include "unsorted/fn_0071afa0_pointer.h"





// The compiler's implicit copy constructor of the class's exception.
// FUNCTION: STARFLEETOP 0x0071af70 ??0tAsyncDataHandlerExcpetion@tImpl@tAsyncDataHandler@nSwitch@@QAE@ABV0123@@Z

// MATCH-ONLY: never called; makes VC6 emit the copy constructor above.
void fn_0071af70_use( const nSwitch::tAsyncDataHandler::tImpl::tAsyncDataHandlerExcpetion& source )
{
	throw source;
}

// The casts here and in 0x0071b150 name the folded callees by their one symbol each.
// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the second call,
// the library's copy of tOptex::Leave (unsorted/fn_00719a70_optex.h).
// FUNCTION: STARFLEETOP 0x0071afa0
void nSwitch::tAsyncDataHandler::tImpl::fn_0071afa0( nSwitch::tObject_007197c0* procedure )
{
	int16 id = procedure->fn_0071a460();
	if ( id != 0 )
	{
		( (fn_00719a70_optex&)procedure->field_00 ).fn_00719a70();
		procedure->fn_00719f30();
		procedure->fn_00719ca0();
		( (std::vector<int16u>*)( (fn_0071afa0_wrapper&)field_38 ).Lock().operator->() )->push_back( *(const int16u*)&id );
	}
}

// FUNCTION: STARFLEETOP 0x0071b150
int16 nSwitch::tAsyncDataHandler::tImpl::fn_0071b150( int32u arg, tConstSmartPtr<tRefCount> object )
{
	fn_0071b150_pointer< std::vector<unsigned long> > pCurProcedures( (fn_0071afa0_wrapper&)field_20 );
	int16 id = pCurProcedures->size() + 1;
	pCurProcedures->push_back( (unsigned long)new tObject_007197c0( arg, id, object ) );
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
