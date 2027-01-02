//	fn_007133b0_tree.h: the trees of nDatabase::tDatabase's two maps, objects by ID and objects by
//	allocator, with the names their shared members are claimed under.

#ifndef fn_007133b0_tree_h
#define fn_007133b0_tree_h

#pragma once

#include <map>
#include <set>
#include <utility>
#include <vector>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00571ade_pair.h"

// The tree whose iterator's _Inc (0x007133b0) the original shares between its trees.
typedef std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::_Imp fn_007133b0_tree;
#ifdef fn_007133b0_INLINE_INC
// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, for the unit whose copy of
// std::_Distance (0x007072b0) expands it.
template<> inline void fn_007133b0_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}
#else
template<> void fn_007133b0_tree::iterator::_Inc();
#endif
template<> fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _P );
template<> void fn_007133b0_tree::_Erase( _Nodeptr _X );
template<> fn_007133b0_tree::const_iterator fn_007133b0_tree::lower_bound( const nDatabase::tID& _Kv ) const;
template<> fn_007133b0_tree::_Pairii fn_007133b0_tree::equal_range( const nDatabase::tID& _Kv );
template<> fn_007133b0_tree::_Nodeptr fn_007133b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );
template<> void fn_007133b0_tree::iterator::_Dec();
template<> fn_007133b0_tree::iterator fn_007133b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00706fe0
template<> fn_007133b0_tree::_Pairib fn_007133b0_tree::insert( const value_type& _V );	// 0x007068d0
namespace std
{
template<> inline void _Construct( pair<const nDatabase::tID, nDatabase::tDatabaseObject*>* _P, const pair<const nDatabase::tID, nDatabase::tDatabaseObject*>& _V );	// 0x00707310
template<> void _Distance( fn_007133b0_tree::iterator _F, fn_007133b0_tree::iterator _L, unsigned int& _N );	// 0x007072b0
}
template<> std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::_Pairib std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::insert( const value_type& _X );	// 0x007062f0

// The database's index of objects by allocator, by the SDK library's names for 0x007061d0,
// 0x007064b0 (its single-element erase) and 0x00706890 (its subtree erase).
typedef std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Imp fn_007061d0_tree;
template<> void fn_007061d0_tree::iterator::_Inc();
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _P );
template<> void fn_007061d0_tree::_Erase( _Nodeptr _X );
template<> std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Pairib std::map<long, std::vector<nDatabase::tDatabaseObject*> >::insert( const value_type& _X );	// 0x007060e0

// MATCH-ONLY: the original calls the value's destructor (0x00571ade) directly.
template<> inline void fn_007061d0_tree::_Destval( _Tptr _P )
{
	( (fn_00571ade_pair *)_P )->~fn_00571ade_pair();
}

// MATCH-ONLY: the original's copy of the value's destructor (0x0070ca70) carries the name of the storage's
// block map, whose value has the same code.
typedef std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ca70_pair;
template<> inline void fn_007133b0_tree::_Destval( _Tptr _P )
{
	( (fn_0070ca70_pair *)_P )->~fn_0070ca70_pair();
}

#endif // fn_007133b0_tree_h
