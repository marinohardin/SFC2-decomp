#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define ASYNC_PROCEDURE_START	// MATCH-ONLY: declares 0x00718db0
#include "unsorted/fn_00404ece_Streambuf.h"	// MATCH-ONLY: sputc is called (0x00404ece), never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include <string>
#include <vector>

// MATCH-ONLY: the vector of identifiers with the library's inline members, and its erase (0x0071b740)
// declared only, so that it stays a call.
namespace std
{
template<> class vector<short, allocator<short> >
{
public:
	typedef short* iterator;

	iterator begin() { return _First; }
	iterator end() { return _Last; }
	size_t size() const { return _First == 0 ? 0 : _Last - _First; }
	bool empty() const { return size() == 0; }
	short& back() { return *( end() - 1 ); }
	void pop_back() { erase( end() - 1 ); }
	iterator erase( iterator _P );

protected:
	allocator<short> _Al;
	iterator _First, _Last, _End;
};
}
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X );	// 0x0071b780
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
template<> void std::vector< int16u >::insert( iterator _P, size_type _M, const int16u& _X );	// 0x0071b990
#include "unsorted/tObject_007197c0.h"
#include "unsorted/nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion.h"
#include "unsorted/fn_00719a70_optex.h"
#include "unsorted/fn_0071afa0_pointer.h"
#include "unsorted/fn_00719990_optex.h"
#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_007186e0_holder.h"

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

// MATCH-ONLY: the pointer slot 2 passes; its inline constructor stores the argument's address first.
template<> class tSmartPtr<tLanguageTag> : public tConstSmartPtr<tLanguageTag>
{
public:
	__forceinline tSmartPtr( tLanguageTag* pObject ) : tConstSmartPtr<tLanguageTag>( pObject ) {}
};

// The call stack recorded with the last exception (Common/FunctionWrapper.cpp).
namespace nFunctionWrapper
{
	std::string GetExceptionCallstack();
}
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Clear)();	// MATCH-ONLY: the SDK's empty nFunctionWrapper::ClearExceptionCallstack, folded with LogThreadEvent (0x006c9980)

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined below; as in Common/Thread/Thread.cpp, but the original calls the string's
// operator[] (0x0070aba0) here.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		std::streambuf* buffer = stream.rdbuf();
#pragma inline_depth(0)
		const char& character = text[i];
#pragma inline_depth()
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), buffer->sputc( character ) ) )
			break;
	}
	return stream;
}

// MATCH-ONLY: the SDK's access pointer as 0x0071aaa0 expands it: the accessors and Done call the guard's
// destructor (0x00429a18), and the destructor calls the shared Done (0x0072cae0).
template< typename tnPtrType >
class fn_0071aaa0_pointer : public fn_0071b150_access
{
public:
	__forceinline fn_0071aaa0_pointer( fn_0071afa0_wrapper& wrapper )
		: fn_0071b150_access( wrapper )
	{
	}

	__forceinline ~fn_0071aaa0_pointer()
	{
		( (fn_0071afa0_wrapper::iPtr*)this )->Done();
	}

	__forceinline tnPtrType* operator->()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline tnPtrType& operator*()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
		return *fPointer;
	}

	__forceinline void Done()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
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

// Reaches the handler's address, which is protected in tDataHandler.
class fn_0071aaa0_handler : public nSwitch::tAsyncDataHandler
{
	friend class nSwitch::tAsyncDataHandler::tImpl;
};

// MATCH-ONLY: the two members that take a smart pointer by value, with the pointer type by which the
// shared constructor is known.
typedef int16 ( nSwitch::tAsyncDataHandler::tImpl::*fn_0071b150_function )( int32u, tSmartPtr<tLanguageTag> );
typedef void ( nSwitch::tObject_007197c0::*fn_00719ad0_function )( int32u, int16, tSmartPtr<tLanguageTag> );

// HYPOTHESIS: one register differs. The original reloads this into ebx where the first block ends and
// again after the inner handler, and calls 0x0071afa0 through it; here that one call loads this from
// the frame, which is 5 bytes shorter and shifts every later byte. Without the loop that writes the
// call stack in the inner handler VC6 makes the original's choice.
// FUNCTION: STARFLEETOP 0x0071aaa0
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
			fn_0071aaa0_pointer< std::vector<fn_007186e0_holder*> > pCallbacks( (fn_0071afa0_wrapper&)field_08 );
#line 402
			validate_throw( pCallbacks->size() > arg1 && (*pCallbacks)[ arg1 ] != NULL, tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );
			tAsyncProcedure* pProcedure = NULL;
			( (tCallback<tAsyncProcedure**>*)(*pCallbacks)[ arg1 ]->m_04 )->Callback( &pProcedure );
			pCallbacks.Done();
			validate_throw( pProcedure != NULL, tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );

			fn_0071aaa0_pointer< std::vector<int16> > pIDs( (fn_0071afa0_wrapper&)field_38 );
			if( !pIDs->empty() )
			{
				id = pIDs->back();
				pIDs->pop_back();
				pIDs.Done();
				procedure = fn_0071b2e0( id );
#line 418
				validate_throw( !procedure->fn_0071a1a0(), tAsyncDataHandlerExcpetion( __FILE__, __LINE__ ) );
				( procedure->*(fn_00719ad0_function)&tObject_007197c0::fn_00719ad0 )( arg1, id, (tLanguageTag*)pProcedure );
			}
			else
			{
				pIDs.Done();
				id = ( this->*(fn_0071b150_function)&tImpl::fn_0071b150 )( arg1, (tLanguageTag*)pProcedure );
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
		if( procedure != NULL )
			( (fn_00719a70_optex&)procedure->field_00 ).fn_00719a70();
		throw;
	}
}
#line 229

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
