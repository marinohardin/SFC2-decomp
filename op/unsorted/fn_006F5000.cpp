// Unit:      unsorted/fn_006F5000.cpp
// Functions: 0x006f5040 to 0x006f53a0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define OUT_OF_RANGE_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see unsorted/logic_error.h
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Database/Database.h"
#include <list>
#include "unsorted/tGLSurfMgr.h"
extern "C" int atexit(void (*func)(void));
void fn_004bd431();
// The library's pop_back; the destroy leaves no code, since a queued item has no destructor.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f51a0
template<> void std::deque<tThreadPool::tWork>::pop_back()
{
	if( !empty() )
	{
		if( --_Size == 0 )
		{
			_Offset = 0;
		}
	}
}
// The library's insert.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f51c0
template<> std::list<tThread*>::iterator std::list<tThread*>::insert( std::list<tThread*>::iterator _P, tThread* const& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = _Buynode( _S, _Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}
// MATCH-ONLY: the specialization above is inline, so only this makes the compiler emit it.
template class std::list<tThread*>;
// MATCH-ONLY: written as a specialization so the deque's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f5220
template<> void std::deque<nDatabase::tDatabase::tLockInfo>::_Freemap()
{
	for( size_type index = _Mapsize; 0 < index; )
	{
		_Alval.deallocate( _Map[--index], 4096 / sizeof( nDatabase::tDatabase::tLockInfo ) );
	}
	_Alval.deallocate( (nDatabase::tDatabase::tLockInfo*)_Map, _Mapsize );
	_Mapsize = 0;
	_Map = 0;
}
// The library's fill_n.
// MATCH-ONLY: written as an overload, which VC6 gives the instantiation's symbol, since it cannot
// specialize the library's template for a pointer.
namespace std
{
// FUNCTION: STARFLEETOP 0x006f5260
inline void fill_n( nDatabase::tDatabase::tLockInfo** _F, unsigned int _N, nDatabase::tDatabase::tLockInfo* const& _X )
{
	for( ; 0 < _N; --_N, ++_F )
	{
		*_F = _X;
	}
}
}

// The deleting destructor of tCleanupGlobalPointer<tThreadPool>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006f5280 ??_G?$tCleanupGlobalPointer@VtThreadPool@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tThreadPool >;

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f52f0
void fn_006f52f0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f835; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5330
// FUNCTION: STARFLEETOP 0x006f5320
// FUNCTION: STARFLEETOP 0x006f5310
fn_0074d41f_Object g_00c7f835;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f834; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5370
// FUNCTION: STARFLEETOP 0x006f5360
// FUNCTION: STARFLEETOP 0x006f5350
fn_0074d8ad_Object g_00c7f834;
// HYPOTHESIS: a pointer with a flag that says whether it is owned, as 0x006f55f0 releases it. mDone is
// the table's name for the empty body at 0x006c9980; the pointer's real type is not known.
class g_00c7f828_object
{
public:
	g_00c7f828_object() : field_0( false ), field_4( 0 ) {}
	~g_00c7f828_object()
	{
		if( field_0 )
		{
			tGLSurfMgr* object = field_4;
			if( object != 0 )
			{
				object->tGLSurfMgr::mDone();
				operator delete( object );
			}
		}
	}

	bool field_0;
	tGLSurfMgr* field_4;
};

// HYPOTHESIS: a static member, as its guarded destructor shows; its class is not known.
class g_00c7f828_Owner
{
public:
	static g_00c7f828_object g_00c7f828;
};

// FUNCTION: STARFLEETOP 0x006f53b0
// FUNCTION: STARFLEETOP 0x006f53a0
// FUNCTION: STARFLEETOP 0x006f5390
g_00c7f828_object g_00c7f828_Owner::g_00c7f828;

// MATCH-ONLY: makes VC6 emit fill_n, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_006f5260( nDatabase::tDatabase::tLockInfo** locks ) { std::fill_n( locks, 0u, *locks ); }
#pragma inline_depth()
