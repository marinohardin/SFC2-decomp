// Unit:      unsorted/fn_00705000.cpp
// Functions: 0x00705d10 to 0x00705e10, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_INSERT	// MATCH-ONLY: the tree's insert is called, never emitted here
#define LENGTH_ERROR_CONSTRUCTOR_DECLARED	// MATCH-ONLY: length_error's constructor is called (0x006f5040), never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_CONSTRUCTOR_CHARS	// MATCH-ONLY: the string's constructor from text (0x0040a9ca) is called, never emitted here
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' other members are called, never emitted here
#include <map>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Thread/ThreadPool.h"	// tThreadPool, and the std::deque it holds
namespace nDatabase { class tDatabaseObject; }
// The library's map::operator[] of the database's objects by ID.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is, so that a linker takes it beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x00705d30
template<> inline nDatabase::tDatabaseObject*& std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::operator[]( const nDatabase::tID& _Kv )
{
	iterator _P = insert( value_type( _Kv, (nDatabase::tDatabaseObject*)0 ) ).first;
	return ( (*_P).second );
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00705d30_use( std::map<nDatabase::tID, nDatabase::tDatabaseObject*>* objects, const nDatabase::tID& id )
{
	nDatabase::tDatabaseObject*& (std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::*at)( const nDatabase::tID& ) = &std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::operator[];
	(objects->*at)( id );
}
// The destructor of the thread pool's work queue: the library's clear() and _Freemap(), expanded.
// MATCH-ONLY: written as an inline specialization, as for 0x00705d30.
// FUNCTION: STARFLEETOP 0x00705db0
template<> inline std::deque<tThreadPool::tWork>::~deque()
{
	while( !empty() )
	{
		if( !empty() )
		{
			if( --_Size == 0 )
			{
				_Offset = 0;
			}
		}
	}
	for( size_type _M = _Mapsize; 0 < _M; )
	{
		operator delete( _Map[--_M] );
	}
	operator delete( _Map );
	_Mapsize = 0;
	_Map = 0;
}
// MATCH-ONLY: never called; inline_depth( 0 ) makes VC6 emit the specialization above out of line.
#pragma inline_depth( 0 )
void fn_00705db0_use( std::deque<tThreadPool::tWork>* queue )
{
	queue->~deque();
}
#pragma inline_depth()
// The library's push_back of the database's queue of locks, with its _Growmap( 1 ) expanded.
// MATCH-ONLY: written as an inline specialization, as for 0x00705d30. The original expands the
// allocator's members and the first copy and fill, and calls length_error's constructor and the other
// copies and fills: inline_depth( 0 ) keeps the calls, and what it expands is written out.
#pragma inline_depth( 0 )
// HYPOTHESIS: not exact: the original's frame is 4 bytes larger (0x38 against 0x34), with an unused
// slot above the length_error object; every other instruction agrees.
// FUNCTION: STARFLEETOP 0x00705e10
template<> inline void std::deque<nDatabase::tDatabase::tLockInfo>::push_back( const nDatabase::tDatabase::tLockInfo& _X )
{
	if( ( _Offset + _Size ) % 256 == 0 && _Mapsize <= ( _Size + 256 ) / 256 )
	{
		typedef nDatabase::tDatabase::tLockInfo* _Tptr;
		const size_type _Blocks = 0xfffff;	// max_size() / 256
		size_type _Count = 1;
		if( _Blocks - _Mapsize < _Count )
		{
			throw std::length_error( "deque<T> too long" );
		}
		size_type _Inc = _Mapsize / 2;
		if( _Inc < 8 )
		{
			_Inc = 8;
		}
		if( _Count < _Inc && _Mapsize <= _Blocks - _Inc )
		{
			_Count = _Inc;
		}
		size_type _Myboff = _Offset / 256;
		int _Bytes = ( _Mapsize + _Count ) * sizeof( _Tptr );
		if( _Bytes < 0 )
		{
			_Bytes = 0;
		}
		_Tptr* _Newmap = (_Tptr*)operator new( _Bytes );
		_Tptr* _Myptr = _Newmap + _Myboff;
		_Tptr* _L = _Map + _Mapsize;
		for( _Tptr* _F = _Map + _Myboff; _F != _L; ++_Myptr, ++_F )
		{
			*_Myptr = *_F;
		}
		if( _Myboff <= _Count )
		{
			size_type _N = _Count - _Myboff;
			_Myptr = std::copy( _Map, _Map + _Myboff, _Myptr );
			for( ; 0 < _N; --_N, ++_Myptr )
			{
				*_Myptr = 0;
			}
			std::fill_n( _Newmap, _Myboff, (_Tptr)0 );
		}
		else
		{
			std::copy( _Map, _Map + _Count, _Myptr );
			_Myptr = std::copy( _Map + _Count, _Map + _Myboff, _Newmap );
			std::fill_n( _Myptr, _Count, (_Tptr)0 );
		}
		operator delete( _Map );
		_Map = _Newmap;
		_Mapsize += _Count;
	}
	size_type _Newoff = _Offset + _Size;
	size_type _Block = _Newoff / 256;
	if( _Mapsize <= _Block )
	{
		_Block -= _Mapsize;
	}
	if( _Map[_Block] == 0 )
	{
		_Map[_Block] = (nDatabase::tDatabase::tLockInfo*)operator new( 256 * sizeof( nDatabase::tDatabase::tLockInfo ) );
	}
	++_Size;
	nDatabase::tDatabase::tLockInfo* _P = _Map[_Block] + _Newoff % 256;
	if( _P != 0 )
	{
		*_P = _X;
	}
}
#pragma inline_depth()
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_emit_00705e10( std::deque<nDatabase::tDatabase::tLockInfo>* locks, const nDatabase::tDatabase::tLockInfo& lock )
{
	void (std::deque<nDatabase::tDatabase::tLockInfo>::*push)( const nDatabase::tDatabase::tLockInfo& ) = &std::deque<nDatabase::tDatabase::tLockInfo>::push_back;
	(locks->*push)( lock );
}
