// Unit:      unsorted/fn_0071B690.cpp
// Functions: 0x0071b690 to 0x0071bef0, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include <ios>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7fda5; its name is not known.
// FUNCTION: STARFLEETOP 0x0071b690
fn_0074d41f_Object g_00c7fda5;

// HYPOTHESIS: the atexit registration of a global; its destructor wrapper is at 0x0071b6b0.
void fn_0071b6b0();

// FUNCTION: STARFLEETOP 0x0071b6a0
void fn_0071b6a0()
{
	atexit(fn_0071b6b0);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fda5; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x0071b6b0
void fn_0071b6b0()
{
	((std::ios_base::Init*)&g_00c7fda5)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fda4; its name is not known.
// FUNCTION: STARFLEETOP 0x0071b6f0
// FUNCTION: STARFLEETOP 0x0071b6e0
// FUNCTION: STARFLEETOP 0x0071b6d0
fn_0074d8ad_Object g_00c7fda4;

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"

// The SDK's inline tOptex members, as in Common/Timer/HeartbeatTimer.cpp; Optex.h declares them
// only. TryEnter, Leave and the vector's _Destroy stay calls in the destructors below because the
// compiler stops expanding there; that needs the bodies of TryEnter and Leave in view.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store before the member's destructor (as in unsorted/fn_00544000.cpp).
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

namespace OSSPECIFIC
{
	extern LONG (*OS_InterlockedCompareExchange)( LPLONG Destination, LONG Exchange, LONG Comperand );
}

inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
}

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		// MATCH-ONLY: the cast names the vector's folded _Destroy (0x006dfe40) by the element type
		// the symbol table knows it under; the instantiations below differ only in that name.
		delete reinterpret_cast< std::vector< int16u >* >( fpPointer );
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

namespace nSwitch { class tObject_007197c0; }
namespace nDatabase { class tDatabaseObject; }

// HYPOTHESIS: the two instantiations are the wrappers nSwitch::tAsyncDataHandler::tImpl holds at
// +0x38 and +0x20 (Switch/AsyncDataHandler.cpp). The bytes show a wrapped vector of elements with
// no destructor, not the element types or which of the two is which.
typedef tSingleAccessWrapper< std::vector< int16 > > fn_0071bba0_wrapper;
typedef tSingleAccessWrapper< std::vector< nSwitch::tObject_007197c0* > > fn_0071bef0_wrapper;

// The library's range erase of a vector of objects, claimed where the linker kept it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0071b700
template<> std::vector< nDatabase::tDatabaseObject* >::iterator std::vector< nDatabase::tDatabaseObject* >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

// MATCH-ONLY: its address is taken so that the specialization above is emitted.
std::vector< nDatabase::tDatabaseObject* >::iterator ( std::vector< nDatabase::tDatabaseObject* >::*g_fn_emit_0071b700 )( std::vector< nDatabase::tDatabaseObject* >::iterator, std::vector< nDatabase::tDatabaseObject* >::iterator ) = &std::vector< nDatabase::tDatabaseObject* >::erase;

// The library's one-element erase of a vector of 16-bit elements, claimed where the linker kept it.
// HYPOTHESIS: int16, the element type of the wrapped vectors here; the bytes show only its size.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0071b740
template<> std::vector< int16 >::iterator std::vector< int16 >::erase( iterator _P )
{
	std::copy( _P + 1, end(), _P );
	_Destroy( end() - 1, _Last );
	--_Last;
	return (_P);
}

// MATCH-ONLY: its address is taken so that the specialization above is emitted.
std::vector< int16 >::iterator ( std::vector< int16 >::*g_fn_emit_0071b740 )( std::vector< int16 >::iterator ) = &std::vector< int16 >::erase;

// The library's insert of a vector of unsigned long, claimed where the linker kept it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0071b780
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: its address is taken so that the specialization above is emitted.
void ( std::vector< unsigned long >::*g_fn_emit_0071b780 )( std::vector< unsigned long >::iterator, std::vector< unsigned long >::size_type, const unsigned long& ) = &std::vector< unsigned long >::insert;

// The library's insert of a vector of unsigned short, claimed where the linker kept it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0071b990
template<> void std::vector< int16u >::insert( iterator _P, size_type _M, const int16u& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: its address is taken so that the specialization above is emitted.
void ( std::vector< int16u >::*g_fn_emit_0071b990 )( std::vector< int16u >::iterator, std::vector< int16u >::size_type, const int16u& ) = &std::vector< int16u >::insert;

// MATCH-ONLY: the destructors are written as specializations so that each claim has a line of its
// own.
// FUNCTION: STARFLEETOP 0x0071bba0
template<> tSingleAccessWrapper< std::vector< int16 > >::~tSingleAccessWrapper()
{
	Delete();
}

#define OPTEX_FILE "..\\Common\\Thread\\Optex.cpp"	// MATCH-ONLY: the inlined check names the original's file
#include <list>
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"
#include "unsorted/tJobManager.h"

// The SDK's inline constructor, which AccessPointer.h only declares.
template< typename tnPtrType, typename tnPtrGuard >
inline tAccessPointer<tnPtrType,tnPtrGuard>::tAccessPointer( tnPtrType* pointer, const tnPtrGuard* pointerGuard ) :
	fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() ),
	fPointer( pointer ),
	fPointerGuard( pointerGuard )
{
}

// The one copy of Lock the linker kept for every wrapper; the symbol table names it for the job
// manager's list.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x0071bcf0
template<> inline tSingleAccessWrapper< std::list< tJobManager::tJob > >::iPtr tSingleAccessWrapper< std::list< tJobManager::tJob > >::Lock()
{
	fPointerOptex.Enter();
	return iPtr( fpPointer, this );
}

// FUNCTION: STARFLEETOP 0x0071bef0
template<> tSingleAccessWrapper< std::vector< nSwitch::tObject_007197c0* > >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specializations above are emitted out of line.
void fn_emit_0071bba0( fn_0071bba0_wrapper* first, fn_0071bef0_wrapper* second )
{
	first->~fn_0071bba0_wrapper();
	second->~fn_0071bef0_wrapper();
}

// MATCH-ONLY: makes VC6 emit Lock, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_0071bcf0( tSingleAccessWrapper< std::list< tJobManager::tJob > >& jobs ) { jobs.Lock(); }
#pragma inline_depth()
