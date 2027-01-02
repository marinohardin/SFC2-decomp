// Unit:      unsorted/fn_00707000.cpp
// Functions: 0x00707230 to 0x00707e60, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_00571ade_pair.h"
#define fn_007073a0_OPAQUE_INDEX	// MATCH-ONLY: the pair specialized below must not be instantiated yet
#include "Common/Database/Database.h"
#include <ios>
#define fn_007133b0_INLINE_INC	// MATCH-ONLY: see 0x007072b0

namespace nDatabase { class tID; }

// The storage's index value, whose destructor is 0x0070ca70.
// MATCH-ONLY: specialized so that it can carry the deleting destructor below, with the
// destructor left out of line.
namespace std
{
	template<> struct pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>
	{
		~pair();
		void* fn_007073a0(unsigned char flags);
	};
}

// The tree's specializations; its header names the pair specialized above.
#include "unsorted/fn_007133b0_tree.h"
#include <algorithm>

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x00707230
template<> fn_007133b0_tree::_Nodeptr fn_007133b0_tree::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// MATCH-ONLY: exists only to make this unit emit the member above out of line; not a function of
// the original.
class fn_emit_00707230 : public fn_007133b0_tree
{
public:
	void	emit( _Nodeptr parent, char color );
};
#pragma inline_depth( 0 )
void fn_emit_00707230::emit( _Nodeptr parent, char color )
{
	_Buynode( parent, color );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00707250
template<> void fn_007133b0_tree::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Distance over the iterators of the database's object map.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x007072b0
template<> void _Distance( fn_007133b0_tree::iterator _F, fn_007133b0_tree::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// MATCH-ONLY: the library's templates at 0x00707310 and 0x007073c0 are written as
// specializations so the copies' bodies sit in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00707310
template<> inline void _Construct( pair<const nDatabase::tID, nDatabase::tDatabaseObject*>* _P, const pair<const nDatabase::tID, nDatabase::tDatabaseObject*>& _V )
{
	new ((void *)_P) pair<const nDatabase::tID, nDatabase::tDatabaseObject*>( _V );
}
}

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// HYPOTHESIS: 0x00707370 is this destructor with ~tCallback inlined into it, the first store
// dropped; the deleting destructor calls it.
// FUNCTION: STARFLEETOP 0x00707350
// FUNCTION: STARFLEETOP 0x00707370
template<>
inline tMemberCallback<nDatabase::tDatabase, unsigned long>::~tMemberCallback()
{}

// MATCH-ONLY: nothing claimed here constructs one, so an explicit instantiation emits the
// vtable and the deleting destructor.
template class tMemberCallback<nDatabase::tDatabase, unsigned long>;

// FUNCTION: STARFLEETOP 0x00707380
void* fn_00571ade_pair::fn_00707380(unsigned char flags)
{
	// MATCH-ONLY: spells out a deleting destructor of a class with no virtual destructor.
	this->fn_00571ade_pair::~fn_00571ade_pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x007073a0
void* std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::fn_007073a0(unsigned char flags)
{
	// MATCH-ONLY: as for 0x00707380.
	this->~pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

namespace std
{
// FUNCTION: STARFLEETOP 0x007073c0
template<> inline nDatabase::tDatabaseObject** remove_copy( nDatabase::tDatabaseObject** _F, nDatabase::tDatabaseObject** _L, nDatabase::tDatabaseObject** _X, nDatabase::tDatabaseObject* const& _V )
{
	for ( ; _F != _L; ++_F )
		if ( !( *_F == _V ) )
			*_X++ = *_F;
	return ( _X );
}
}

// MATCH-ONLY: makes VC6 emit the two copies above out of line.
#pragma inline_depth( 0 )
void fn_emit_00707310( std::pair<const nDatabase::tID, nDatabase::tDatabaseObject*>* value,
	nDatabase::tDatabaseObject** objects, nDatabase::tDatabaseObject* const& object )
{
	std::_Construct( value, *value );
	std::remove_copy( objects, objects, objects, object );
}
#pragma inline_depth()

namespace std
{
template<> inline void _Distance( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, int& _N );	// 0x00707940

// The library's binary search over the database's locks.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00707400
template<> inline deque<nDatabase::tDatabase::tLockInfo>::iterator _Lower_bound( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, const unsigned long& _V, int* )
{
	int _N = 0;
	_Distance( _F, _L, _N );
	for ( ; 0 < _N; )
	{
		int _N2 = _N / 2;
		deque<nDatabase::tDatabase::tLockInfo>::iterator _M = _F;
		advance( _M, _N2 );
		if ( *_M < _V )
			_F = ++_M, _N -= _N2 + 1;
		else
			_N = _N2;
	}
	return ( _F );
}
}

// MATCH-ONLY: makes VC6 emit the search above out of line.
#pragma inline_depth( 0 )
void fn_emit_00707400( std::deque<nDatabase::tDatabase::tLockInfo>::iterator it, const unsigned long& id )
{
	std::_Lower_bound( it, it, id, (int*)0 );
}
#pragma inline_depth()

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007074b0
void fn_007074b0()
{
	atexit(fn_004bd431);
}

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x007074c0
template<> inline std::deque<nDatabase::tDatabase::tLockInfo>::iterator std::deque<nDatabase::tDatabase::tLockInfo>::iterator::operator+( ptrdiff_t _N ) const
{
	iterator _Tmp = *this;
	return ( _Tmp += _N );
}

// MATCH-ONLY: the comparison of the iterators, as the sort expands it.
#include "unsorted/fn_007074e0_iterator.h"






// The library's sort over the database's locks.
namespace std
{
template<> inline nDatabase::tDatabase::tLockInfo _Median( nDatabase::tDatabase::tLockInfo _X, nDatabase::tDatabase::tLockInfo _Y, nDatabase::tDatabase::tLockInfo _Z );	// 0x00707bc0
template<> inline deque<nDatabase::tDatabase::tLockInfo>::iterator _Unguarded_partition( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, nDatabase::tDatabase::tLockInfo _P );	// 0x00707c60

// FUNCTION: STARFLEETOP 0x007074e0
template<> inline void _Sort( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, nDatabase::tDatabase::tLockInfo* )
{
	for ( ; _SORT_MAX < _L - _F; )
	{
		deque<nDatabase::tDatabase::tLockInfo>::iterator _M = _Unguarded_partition( _F, _L, _Median( nDatabase::tDatabase::tLockInfo( *_F ),
			nDatabase::tDatabase::tLockInfo( *( _F + ( _L - _F ) / 2 ) ), nDatabase::tDatabase::tLockInfo( *( _L - 1 ) ) ) );
		if ( _L - _M <= _M - _F )
			_Sort( _M, _L, _Val_type( _F ) ), _L = _M;
		else
			_Sort( _F, _M, _Val_type( _F ) ), _F = _M;
	}
}

// FUNCTION: STARFLEETOP 0x00707830
template<> inline void _Unguarded_insert( deque<nDatabase::tDatabase::tLockInfo>::iterator _L, nDatabase::tDatabase::tLockInfo _V )
{
	for ( deque<nDatabase::tDatabase::tLockInfo>::iterator _M = _L; _V < *--_M; _L = _M )
		*_L = *_M;
	*_L = _V;
}

// FUNCTION: STARFLEETOP 0x00707940
template<> inline void _Distance( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, int& _N )
{
	_N += _L - _F;
}

// FUNCTION: STARFLEETOP 0x00707960
template<> inline void _Insertion_sort_1( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, nDatabase::tDatabase::tLockInfo* )
{
	if ( _F != _L )
		for ( deque<nDatabase::tDatabase::tLockInfo>::iterator _M = _F; ++_M != _L; )
		{
			nDatabase::tDatabase::tLockInfo _V = *_M;
			if ( !( _V < *_F ) )
				_Unguarded_insert( _M, _V );
			else
			{
				copy_backward( _F, _M, _M + 1 );
				*_F = _V;
			}
		}
}

// FUNCTION: STARFLEETOP 0x00707bc0
template<> inline nDatabase::tDatabase::tLockInfo _Median( nDatabase::tDatabase::tLockInfo _X, nDatabase::tDatabase::tLockInfo _Y, nDatabase::tDatabase::tLockInfo _Z )
{
	if ( _X < _Y )
		return ( _Y < _Z ? _Y : _X < _Z ? _Z : _X );
	else
		return ( _X < _Z ? _X : _Y < _Z ? _Z : _Y );
}

// FUNCTION: STARFLEETOP 0x00707c60
template<> inline deque<nDatabase::tDatabase::tLockInfo>::iterator _Unguarded_partition( deque<nDatabase::tDatabase::tLockInfo>::iterator _F, deque<nDatabase::tDatabase::tLockInfo>::iterator _L, nDatabase::tDatabase::tLockInfo _P )
{
	for ( ; ; ++_F )
	{
		for ( ; *_F < _P; ++_F )
			;
		for ( ; _P < *--_L; )
			;
		if ( _L <= _F )
			return ( _F );
		iter_swap( _F, _L );
	}
}
}

// MATCH-ONLY: makes VC6 emit the seven copies above out of line.
#pragma inline_depth( 0 )
void fn_emit_007074c0( std::deque<nDatabase::tDatabase::tLockInfo>::iterator it, int& n,
	const nDatabase::tDatabase::tLockInfo& lock )
{
	it + 1;
	std::_Sort( it, it, (nDatabase::tDatabase::tLockInfo*)0 );
	std::_Unguarded_insert( it, lock );
	std::_Distance( it, it, n );
	std::_Insertion_sort_1( it, it, (nDatabase::tDatabase::tLockInfo*)0 );
	std::_Median( lock, lock, lock );
	std::_Unguarded_partition( it, it, lock );
}
#pragma inline_depth()

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc99; its name is not known.
// FUNCTION: STARFLEETOP 0x00707e10
fn_0074d41f_Object g_00c7fc99;

void fn_00707e30();

// FUNCTION: STARFLEETOP 0x00707e20
void fn_00707e20()
{
	atexit(fn_00707e30);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fc99.
// FUNCTION: STARFLEETOP 0x00707e30
void fn_00707e30()
{
	((std::ios_base::Init*)&g_00c7fc99)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc98; its name is not known.
// FUNCTION: STARFLEETOP 0x00707e70
// FUNCTION: STARFLEETOP 0x00707e60
// FUNCTION: STARFLEETOP 0x00707e50
fn_0074d8ad_Object g_00c7fc98;
