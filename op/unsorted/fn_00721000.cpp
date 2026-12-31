// Unit:      unsorted/fn_00721000.cpp
// Functions: 0x00721040 to 0x00721ef0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define OPTEX_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: tOptex's constructor (0x007212c0) is defined below, inline as in the header
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/tLanguageTag.h"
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
			std::_Destroy( &_Value( root ) );	// calls the pair's deleting destructor (0x007225a0)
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

// The class is in unsorted/fn_00721040_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_00721040_tree.h"






// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00721040
void fn_00721040_tree::fn_00721040()
{
	((fn_00721040_impl *)this)->destroy();
}

// HYPOTHESIS: reads as the constructor of a pair of a 4-byte key and a smart pointer; neither type
// is recovered.
#include "unsorted/fn_00721100_pair.h"








// FUNCTION: STARFLEETOP 0x00721100
fn_00721100_pair* fn_00721100_pair::fn_00721100( const int32& key, tRefCount* const& object )
{
	f00 = key;
	f04 = object;
	if( f04 )
		f04->AddRef();
	return this;
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb9; its name is not known.
// FUNCTION: STARFLEETOP 0x00721140
fn_0074d41f_Object g_00c7fdb9;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00721160 is not defined in a unit yet.
void fn_00721160();

// FUNCTION: STARFLEETOP 0x00721150
void fn_00721150()
{
	atexit(fn_00721160);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb8; its name is not known.
// FUNCTION: STARFLEETOP 0x007211a0
// FUNCTION: STARFLEETOP 0x00721190
// FUNCTION: STARFLEETOP 0x00721180
fn_0074d8ad_Object g_00c7fdb8;

#include <utility>
#include "Common/SmartPtr.h"

#include "unsorted/tLanguageTag.h"

// The library's range erase of the language tags' multimap.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x007211b0
template<> fn_00613c70_tree::iterator fn_00613c70_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}




// The library's equal_range of the language tags' multimap.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x00721260
template<> fn_00613c70_tree::_Pairii fn_00613c70_tree::equal_range( const key_type& _Kv )
{
	return ( _Pairii( lower_bound( _Kv ), upper_bound( _Kv ) ) );
}

#include "Common/Thread/Optex.h"

// FUNCTION: STARFLEETOP 0x007212c0
inline tOptex::tOptex( tThreadState::eUse use, int32u spinCount )
{
	CommonConstructor( use, spinCount, false, NULL );
}

#include "unsorted/fn_005d8703_ptr.h"
#include "unsorted/fn_007212e0_vector.h"

class fn_00720b30_ptr;
namespace std
{
template<> void _Construct( fn_00720b30_ptr* _P, const fn_00720b30_ptr& _V );	// 0x00722420
}

// MATCH-ONLY: the library's _Destroy, the element's destructor (0x005d8703) by the name it is claimed under.
// FUNCTION: STARFLEETOP 0x007212e0
template<> void std::vector< tSmartPtr<tLanguageTag> >::_Destroy( iterator _F, iterator _L )
{
	for( ; _F != _L; ++_F )
		( (fn_005d8703_ptr*)_F )->fn_005d8703_ptr::~fn_005d8703_ptr();
}

// MATCH-ONLY: the library's _Ucopy, with _Construct by the name the symbol table gives it.
// FUNCTION: STARFLEETOP 0x00721310
template<> std::vector< tSmartPtr<tLanguageTag> >::iterator std::vector< tSmartPtr<tLanguageTag> >::_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
{
	for( ; _F != _L; ++_P, ++_F )
		std::_Construct( (fn_00720b30_ptr*)_P, *(const fn_00720b30_ptr*)_F );
	return _P;
}

// MATCH-ONLY: the library's _Ufill, likewise.
// FUNCTION: STARFLEETOP 0x00721350
template<> void std::vector< tSmartPtr<tLanguageTag> >::_Ufill( iterator _F, size_type _N, const tSmartPtr<tLanguageTag>& _X )
{
	for( ; 0 < _N; --_N, ++_F )
		std::_Construct( (fn_00720b30_ptr*)_F, *(const fn_00720b30_ptr*)&_X );
}

// MATCH-ONLY: a user so that the two specializations above are emitted: the members are inline in the
// library's class.
class fn_emit_00721310 : public std::vector< tSmartPtr<tLanguageTag> >
{
public:
	static void Use( iterator (fn_emit_00721310::**copy)( const_iterator, const_iterator, iterator ),
		void (fn_emit_00721310::**fill)( iterator, size_type, const tSmartPtr<tLanguageTag>& ) )
	{
		*copy = &fn_emit_00721310::_Ucopy;
		*fill = &fn_emit_00721310::_Ufill;
	}
};

void fn_emit_00721350( void* use )
{
	*(void (**)())use = (void (*)())&fn_emit_00721310::Use;
}

// The library's single-element erase of the language tags' multimap, which the range erase above calls.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x00721380
template<> fn_00613c70_tree::iterator fn_00613c70_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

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

namespace std
{
template<> void _Construct( fn_00613c70_tree::value_type* _P, const fn_00613c70_tree::value_type& _V );	// 0x00722470
}

// The library's _Insert of the language tags' multimap.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x007217a0
template<> fn_00613c70_tree::iterator fn_00613c70_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	_Consval( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: a user so that the specialization above is emitted: the member is protected and inline
// in the library's class.
class fn_emit_007217a0 : public fn_00613c70_tree
{
public:
	static void Use( iterator (fn_emit_007217a0::**insert)( _Nodeptr, _Nodeptr, const value_type& ) )
	{
		*insert = &fn_emit_007217a0::_Insert;
	}
};

void fn_emit_007217a0_use( void* use )
{
	*(void (**)())use = (void (*)())&fn_emit_007217a0::Use;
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

// The <long> assignment at 0x007219f0.
#include "unsorted/tInterlockedScalar_long_assign.h"

// MATCH-ONLY: a user so that the assignment is emitted out of line.
void fn_emit_007219f0( long (tInterlockedScalar<long>::**assign)( long ) )
{
	*assign = &tInterlockedScalar<long>::operator=;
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

#include "Switch/SwitchDirectory.h"

#include "unsorted/fn_005d8703_ptr.h"
// MATCH-ONLY: the library's _Destroy, the element's destructor (0x005d8703) by the name it is claimed under.
template<> inline void std::vector< tSmartPtr<nSwitch::tInterSwitchConnection> >::_Destroy( iterator _F, iterator _L ) { for( ; _F != _L; ++_F ) ( (fn_005d8703_ptr*)_F )->fn_005d8703_ptr::~fn_005d8703_ptr(); }



// The Delete of nSwitch::tSwitchDirectory's list of pipes, which its destructor (0x0071ef80) calls.
// MATCH-ONLY: written as a specialization so that the claim has a line of its own; inline, as the
// SDK's is, so that every unit's copy is of one kind.
// FUNCTION: STARFLEETOP 0x00721bd0
template<> inline void tSingleAccessWrapper< std::vector< tSmartPtr< nSwitch::tInterSwitchConnection > > >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
typedef tSingleAccessWrapper< std::vector< tSmartPtr< nSwitch::tInterSwitchConnection > > > fn_00721bd0_wrapper;
void fn_emit_00721bd0( void (fn_00721bd0_wrapper::**member)() )
{
	*member = &fn_00721bd0_wrapper::Delete;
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

#include "unsorted/MapObject.h"
#include "unsorted/fn_007225c0_tree.h"

// The Delete that nSwitch::tSwitchDirectory's constructor (0x0071eb90) reaches through SetPointer.
// MATCH-ONLY: written as a specialization so that the claim has a line of its own. The cast names
// the map's destructor (0x007225c0), a body the linker shares, as the SDK library does. Inline, as
// the SDK's is, so that every unit's copy is of one kind.
// FUNCTION: STARFLEETOP 0x00721ef0
template<> inline void tSingleAccessWrapper< std::map< char, eMapObjectType > >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete (fn_007225c0_map*)fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
typedef tSingleAccessWrapper< std::map< char, eMapObjectType > > fn_00721ef0_wrapper;
void fn_emit_00721ef0( void (fn_00721ef0_wrapper::**member)() )
{
	*member = &fn_00721ef0_wrapper::Delete;
}

// MATCH-ONLY: never called; it makes the compiler emit tOptex's constructor (0x007212c0), which is
// inline as in every other unit, so that every copy is of one kind.
#pragma inline_depth( 0 )
void fn_emit_007212c0( tOptex* optex )
{
	new( optex ) tOptex( tThreadState::kUseThreadObject, 0 );
}
#pragma inline_depth()

// MATCH-ONLY: a user so that the range erase (0x007211b0) is emitted: the member is inline in the
// library's class.
typedef fn_00613c70_tree::iterator (fn_00613c70_tree::*fn_emit_007211b0_member)( fn_00613c70_tree::iterator, fn_00613c70_tree::iterator );
void fn_emit_007211b0( fn_emit_007211b0_member* member )
{
	*member = &fn_00613c70_tree::erase;
}
