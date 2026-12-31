// Unit:      unsorted/fn_00705000.cpp
// Functions: 0x00705d10 to 0x00705e10, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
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
