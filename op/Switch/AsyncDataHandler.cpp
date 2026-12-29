#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_EXPANDED_BASE_COPY	// MATCH-ONLY: 0x0071af70 expands it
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
#include "unsorted/fn_00719990_optex.h"


// The copy constructor of the class's exception, the compiler's own in the original.
// FUNCTION: STARFLEETOP 0x0071af70
inline nSwitch::tAsyncDataHandler::tImpl::tAsyncDataHandlerExcpetion::tAsyncDataHandlerExcpetion( const tAsyncDataHandlerExcpetion& other )
	: tBaseException( other, kExpanded )
{
}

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

// MATCH-ONLY: the SDK's scoped lock with its destructor and tOptex::Leave expanded, for Done below.
class fn_0071b2e0_guard
{
public:
	__forceinline fn_0071b2e0_guard( tOptex* optex )
		: fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}

	__forceinline ~fn_0071b2e0_guard()
	{
		if( fNeedToLeave )
			( (fn_0071afa0_optex*)fOptex )->Leave();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the SDK's access pointer as 0x0071b2e0 expands it: the accessors expand their guard whole,
// Done expands tOptex::Leave too, and the destructor calls the guard's destructor (0x00429a18).
template< typename tnPtrType >
class fn_0071b2e0_pointer : public fn_0071b150_access
{
public:
	__forceinline fn_0071b2e0_pointer( fn_0071afa0_wrapper& wrapper )
		: fn_0071b150_access( wrapper )
	{
	}

	__forceinline ~fn_0071b2e0_pointer()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

	__forceinline tnPtrType* operator->()
	{
		fn_0071afa0_guard guard( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline tnPtrType& operator*()
	{
		fn_0071afa0_guard guard( (tOptex*)fAccess );
		return *fPointer;
	}

	__forceinline void Done()
	{
		fn_0071b2e0_guard guard( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

private:
	tnPtrType*			fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the last Enter,
// the library's copy of tOptex::Enter (unsorted/fn_00719990_optex.h).
// FUNCTION: STARFLEETOP 0x0071b2e0
nSwitch::tObject_007197c0* nSwitch::tAsyncDataHandler::tImpl::fn_0071b2e0( int16 id )
{
	if ( id == 0 )
		return NULL;

	int16 index = id - 1;
	fn_0071b2e0_pointer< std::vector<tObject_007197c0*> > pCurProcedures( (fn_0071afa0_wrapper&)field_20 );
	if( !( index < pCurProcedures->size() ) )
	{
		nException::tValidationFailed failed( "index < pCurProcedures->size()", __FILE__, 513 );
		failed.ReportException();
	}
	tObject_007197c0* procedure = (*pCurProcedures)[ index ];
	pCurProcedures.Done();
	( (fn_00719990_optex&)procedure->field_00 ).fn_00719990();
	return procedure;
}
