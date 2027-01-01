// Unit:      unsorted/fn_006F4000.cpp
// Functions: 0x006f4e40 to 0x006f4e40, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define LENGTH_ERROR_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see unsorted/logic_error.h
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_CONSTRUCTOR_CHARS	// MATCH-ONLY: 0x0040a9ca is called, never emitted here
// MATCH-ONLY: the library's length_error, with its constructor (0x006f5040) defined at the end of the
// file: the original calls it, and VC6 expands it here when the class holds the body.
#define LENGTH_ERROR_CONSTRUCTOR_DECLARED
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Database/Database.h"
// The library's copy and fill_n for a deque's map. The linker kept one copy of each for all pointer
// types, under the names they have for the lock entries of the database.
namespace std
{
nDatabase::tDatabase::tLockInfo** copy( nDatabase::tDatabase::tLockInfo** _F, nDatabase::tDatabase::tLockInfo** _L, nDatabase::tDatabase::tLockInfo** _X );	// 0x00687860
void fill_n( nDatabase::tDatabase::tLockInfo** _F, unsigned int _N, nDatabase::tDatabase::tLockInfo* const& _X );	// 0x006f5260
}
// MATCH-ONLY: the library's uninitialized_copy and fill_n where 0x006f4e40 expands them, under names
// of their own, as the same unit also calls fill_n.
typedef nDatabase::tDatabase::tLockInfo* fn_emit_006f4e40_entry;
inline fn_emit_006f4e40_entry* fn_emit_006f4e40_copy( fn_emit_006f4e40_entry* _F, fn_emit_006f4e40_entry* _L, fn_emit_006f4e40_entry* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		*_X = *_F;
	return _X;
}
inline void fn_emit_006f4e40_fill( fn_emit_006f4e40_entry* _F, unsigned int _N, const fn_emit_006f4e40_entry& _X )
{
	for( ; 0 < _N; --_N, ++_F )
		*_F = _X;
}
// The library's push_back, with its _Growmap( 1 ) expanded.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; _Growmap is written
// out because VC6 does not expand a member that builds the string. The casts name the two shared
// routines as they are claimed.
// FUNCTION: STARFLEETOP 0x006f4e40
template<> void std::deque<tThreadPool::tWork>::push_back( const std::allocator<tThreadPool::tWork>::value_type& _X )
{
	typedef std::allocator<tThreadPool::tWork>::value_type tItem;	// tWork itself is private
	typedef fn_emit_006f4e40_entry tEntry;
	enum { kBlockSize = 4096 / sizeof( tItem ), kMinimumMap = 8 };
	const size_type kMaximumMap = (size_type)-1 / sizeof( tItem ) / kBlockSize;

	if( ( _Offset + _Size ) % kBlockSize == 0 && _Mapsize <= ( _Size + kBlockSize ) / kBlockSize )
	{
		size_type _Count = 1;
		if( kMaximumMap - _Mapsize < _Count )
			throw std::length_error( "deque<T> too long" );
		size_type _Inc = _Mapsize / 2;
		if( _Inc < kMinimumMap )
			_Inc = kMinimumMap;
		if( _Count < _Inc && _Mapsize <= kMaximumMap - _Inc )
			_Count = _Inc;
		size_type _Myboff = _Offset / kBlockSize;
		tEntry* _Newmap = (tEntry*)_Alval._Charalloc( ( _Mapsize + _Count ) * sizeof( tEntry ) );
		tEntry* _Myptr = _Newmap + _Myboff;
		_Myptr = fn_emit_006f4e40_copy( (tEntry*)_Map + _Myboff, (tEntry*)_Map + _Mapsize, _Myptr );
		if( _Myboff <= _Count )
		{
			_Myptr = std::copy( (tEntry*)_Map, (tEntry*)_Map + _Myboff, _Myptr );
			fn_emit_006f4e40_fill( _Myptr, _Count - _Myboff, 0 );
			std::fill_n( _Newmap, _Myboff, (tEntry)0 );
		}
		else
		{
			std::copy( (tEntry*)_Map, (tEntry*)_Map + _Count, _Myptr );
			_Myptr = std::copy( (tEntry*)_Map + _Count, (tEntry*)_Map + _Myboff, _Newmap );
			std::fill_n( _Myptr, _Count, (tEntry)0 );
		}
		_Alval.deallocate( _Map, _Mapsize );
		_Map = (tItem**)_Newmap;
		_Mapsize += _Count;
	}

	size_type _Newoff = _Offset + _Size;
	size_type _Block = _Newoff / kBlockSize;
	if( _Mapsize <= _Block )
		_Block -= _Mapsize;
	if( _Map[_Block] == 0 )
		_Map[_Block] = _Alval.allocate( kBlockSize, 0 );
	++_Size;
	_Alval.construct( _Map[_Block] + _Newoff % kBlockSize, _X );
}

// The constructor that 0x006f4e40 calls.
// FUNCTION: STARFLEETOP 0x006f5040
std::length_error::length_error( const string& _S ) : logic_error( _S )
{ *reinterpret_cast< const void* const** >( this ) = g_0079e8a0;	// MATCH-ONLY: see unsorted/logic_error.h
}
