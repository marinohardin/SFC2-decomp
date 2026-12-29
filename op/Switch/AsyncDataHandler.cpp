#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the copy constructor is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define ASYNC_PROCEDURE_START	// MATCH-ONLY: declares 0x00718db0
#include "unsorted/fn_0041a2f0_ostream.h"
#include <string>
#include <vector>

// MATCH-ONLY: the vector of identifiers with the library's inline members, and its erase (0x0071b740)
// and insert declared only, so that they stay calls.
namespace std
{
template<> class vector<short, allocator<short> >
{
public:
	typedef short* iterator;
	typedef const short* const_iterator;

	iterator begin() { return _First; }
	const_iterator begin() const { return _First; }
	iterator end() { return _Last; }
	const_iterator end() const { return _Last; }
	size_t size() const { return _First == 0 ? 0 : _Last - _First; }
	bool empty() const { return size() == 0; }
	short& back() { return *( end() - 1 ); }
	void push_back( const short& _X ) { insert( end(), 1, _X ); }
	void pop_back() { erase( end() - 1 ); }
	void insert( iterator _P, size_t _M, const short& _X );
	iterator erase( iterator _P );

protected:
	allocator<short> _Al;
	iterator _First, _Last, _End;
};
}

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
#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_007186e0_holder.h"
#include "unsorted/fn_00719a70_optex.h"
#include "unsorted/fn_0071c2f0_owner.h"
#include "unsorted/nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion.h"
#include "unsorted/tJobManager.h"
#include "unsorted/fn_00404ece_Streambuf.h"

class tLanguageTag;

// MATCH-ONLY: the smart pointer whose name the shared constructor (0x007227b0) is known by, with that
// member declared only, so that it stays a call; as in unsorted/fn_00720000.cpp.
template<> class tConstSmartPtr<tLanguageTag>
{
public:
	tConstSmartPtr( const tLanguageTag* pObject );
	~tConstSmartPtr();

protected:
	tLanguageTag* fObject;
};

// The call stack recorded with the last exception (Common/FunctionWrapper.cpp).
namespace nFunctionWrapper
{
	std::string GetExceptionCallstack();
}
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Clear)();	// MATCH-ONLY: the SDK's empty nFunctionWrapper::ClearExceptionCallstack, folded with LogThreadEvent (0x006c9980)

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined below; as in Common/Thread/Thread.cpp, but with the string's operator[]
// (0x0070aba0) and the buffer's sputc (0x00404ece) called, as the original has them here.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		fn_00404ece_Streambuf* buffer = (fn_00404ece_Streambuf*)stream.rdbuf();
#pragma inline_depth(0)
		const char& c = text[i];
#pragma inline_depth()
		if( buffer->fn_00404ece( c ) == EOF )
			break;
	}
	return stream;
}

// MATCH-ONLY: the instantiation whose Lock (0x0071bcf0) and Done (0x0072cae0) the linker kept for
// every pointer of this shape.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > fn_0071aaa0_wrapper;

// MATCH-ONLY: the SDK's tAccessPointer::operator-> and Done, which slot 2 expands, on a class with
// the pointer's layout: VC6 expands a function that holds a guard only for __forceinline, which it
// ignores on the template's own members.
class fn_0071aaa0_pointer
{
public:
	__forceinline void* Get()
	{
		tOptex::tGuard lock( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline void Done()
	{
		tOptex::tGuard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

protected:
	byte				fAccess[sizeof( tOptex )];
	void*				fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

// The pointers to the vectors in tImpl's members at +0x08 and +0x38.
class fn_0071aaa0_callbacks : public fn_0071aaa0_pointer
{
public:
	typedef std::vector< fn_007186e0_holder* > tVector;
	__forceinline tVector* operator->() { return (tVector*)Get(); }
	__forceinline tVector& operator*() { return *(tVector*)Get(); }
};

class fn_0071aaa0_ids : public fn_0071aaa0_pointer
{
public:
	typedef std::vector< int16 > tVector;
	__forceinline tVector* operator->() { return (tVector*)Get(); }
};

// Reaches the handler's address, which is protected in tDataHandler.
class fn_0071aaa0_handler : public nSwitch::tAsyncDataHandler
{
	friend class nSwitch::tAsyncDataHandler::tImpl;
};

// MATCH-ONLY: the two members that take a smart pointer by value, with the pointer type by which the
// shared constructor is known.
typedef int16 ( nSwitch::tAsyncDataHandler::tImpl::*fn_0071b150_function )( int32u, tConstSmartPtr<tLanguageTag> );
typedef void ( nSwitch::tObject_007197c0::*fn_00719ad0_function )( int32u, int16, tConstSmartPtr<tLanguageTag> );

// Unclaimed (0x0071aaa0): the analysis ends the function at the call before 0x0071ae96 and starts
// functions of its own at 0x0071aee4 and 0x0071aeea, inside this one's tail, so a claim would cover
// only its head.
// HYPOTHESIS: 74.48% of the listed bytes. The original keeps this in a register after the inner try
// block, where this reloads it, and stores the stack pointer of the two smart pointer arguments one
// step earlier.
void nSwitch::tAsyncDataHandler::tImpl::fn_slot2( int32u arg1, int32u arg2 )
{
	int16 id = (int16)( (int32)arg1 >> 16 );
	tObject_007197c0* procedure = fn_0071b2e0( id );
	if( procedure != NULL && procedure->fn_0071a2f0() )
	{
		nLog::error << "Packet came in for Async, after Async died" << nLog::report;
		return;
	}

	try
	{
		if( procedure == NULL )
		{
			fn_0071aaa0_wrapper::iPtr callbacks = ( (fn_0071aaa0_wrapper&)field_08 ).Lock();
#define pCallbacks ( (fn_0071aaa0_callbacks&)callbacks )
#line 402
			validate_throw( pCallbacks->size() > arg1 && (*pCallbacks)[ arg1 ] != NULL, tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );
			tAsyncProcedure* pProcedure = NULL;
			( (tCallback<tAsyncProcedure**>*)(*pCallbacks)[ arg1 ]->m_04 )->Callback( &pProcedure );
			pCallbacks.Done();
			validate_throw( pProcedure != NULL, tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );

			fn_0071aaa0_wrapper::iPtr ids = ( (fn_0071aaa0_wrapper&)field_38 ).Lock();
#define pIDs ( (fn_0071aaa0_ids&)ids )
			if( !pIDs->empty() )
			{
				id = pIDs->back();
				pIDs->pop_back();
				pIDs.Done();
				procedure = fn_0071b2e0( id );
#line 418
				validate_throw( !procedure->fn_0071a1a0(), tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );
				( procedure->*(fn_00719ad0_function)&tObject_007197c0::fn_00719ad0 )( arg1, id, (const tLanguageTag*)pProcedure );
			}
			else
			{
				pIDs.Done();
				id = ( this->*(fn_0071b150_function)&tImpl::fn_0071b150 )( arg1, (const tLanguageTag*)pProcedure );
				procedure = fn_0071b2e0( id );
			}
			pProcedure->fn_00718db0( ( (fn_0071aaa0_handler*)field_04 )->fMyAddress, id );
			procedure->fn_00719e00();
		}
#line 434
		validate_throw( procedure != NULL && procedure->fn_0071a1a0(), tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );
		try
		{
			procedure->fn_0071a060( (int16)arg1, arg2 );
		}
		catch( nException::tBaseException& exception )
		{
			exception.ReportException( "Exception caught in tAsyncDataHandler, and was thrown out" );
			const std::string callStack = nFunctionWrapper::GetExceptionCallstack();
			::operator<<( nLog::error, callStack ) << nLog::report;
			( (fn_006c9980_Clear)LogThreadEvent )();
		}

		if( procedure->fn_0071a2f0() )
			fn_0071afa0( procedure );
		else
			( (fn_00719a70_optex&)procedure->field_00 ).fn_00719a70();
	}
	catch( ... )
	{
		fn_0071afa0( procedure );
		throw;
	}
}
#undef pCallbacks
#undef pIDs
#line 235 "AsyncDataHandler.cpp"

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
