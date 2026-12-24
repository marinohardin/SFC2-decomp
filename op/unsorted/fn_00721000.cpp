// Unit:      unsorted/fn_00721000.cpp
// Functions: 0x00721040 to 0x00721ef0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_007225a0_object.h"
extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: a library tree (map or set) with the erase, _Erase and _Inc of the language tags'
// multimap.
struct fn_00721040_impl : public fn_00613c70_tree
{
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			((fn_007225a0_object *)&_Value( root ))->fn_007225a0( 0 );	// the pair's deleting destructor
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase.
	void	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// HYPOTHESIS: a library tree (map or set); 0x00721040 is its destructor. Its key and value types
// are not known, so its members are not declared.
class fn_00721040_tree
{
public:
	void fn_00721040();
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00721040
void fn_00721040_tree::fn_00721040()
{
	((fn_00721040_impl *)this)->destroy();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00721160 is not defined in a unit yet.
void fn_00721160();

// FUNCTION: STARFLEETOP 0x00721150
void fn_00721150()
{
	atexit(fn_00721160);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb8; its name is not known.
// FUNCTION: STARFLEETOP 0x00721190
// FUNCTION: STARFLEETOP 0x00721180
fn_0074d8ad_Object g_00c7fdb8;

#include <utility>
#include "Common/SmartPtr.h"

#include "unsorted/tLanguageTag.h"


























// The library's _Erase of the language tags' multimap, which the destructor above calls.
// FUNCTION: STARFLEETOP 0x00721760
template<> void fn_00613c70_tree::_Erase( _Nodeptr _X )
{
	for (_Nodeptr _Y = _X; _Y != _Nil; _X = _Y)
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		std::_Destroy( &_Value( _X ) );
		_Freenode( _X );
	}
}

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"

// The SDK's inline tOptex members, as in unsorted/fn_0071B690.cpp; Optex.h declares them only. The
// wrapper destructor below expands Enter and ~tOptex; TryEnter, Leave and the vector's _Destroy
// stay calls because the compiler stops expanding there, which needs all the bodies in view.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store before the member's destructor.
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
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: the element type is the one the symbol table gives the vector's _Destroy at
// 0x007212e0; the bytes show only a wrapped vector whose elements have a destructor.
typedef tSingleAccessWrapper< std::vector< tSmartPtr< tLanguageTag > > > fn_00721a80_wrapper;

// MATCH-ONLY: the destructor is written as a specialization so that its claim has a line of its own.
// FUNCTION: STARFLEETOP 0x00721a80
template<> tSingleAccessWrapper< std::vector< tSmartPtr< tLanguageTag > > >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_00721a80( fn_00721a80_wrapper* wrapper )
{
	wrapper->~fn_00721a80_wrapper();
}

// MATCH-ONLY: the class whose pointer the wrapper at 0x00721d60 holds; its destructor is the call
// to 0x00721040, by the name the symbol table gives that function.
class fn_00721d60_pointee : public fn_00721040_tree
{
public:
	~fn_00721d60_pointee() { fn_00721040(); }
};

typedef tSingleAccessWrapper< fn_00721d60_pointee > fn_00721d60_wrapper;

// MATCH-ONLY: written as a specialization so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x00721d60
template<> tSingleAccessWrapper< fn_00721d60_pointee >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_00721d60( fn_00721d60_wrapper* wrapper )
{
	wrapper->~fn_00721d60_wrapper();
}
