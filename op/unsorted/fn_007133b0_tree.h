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
template<> void fn_007133b0_tree::iterator::_Inc();
template<> fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _P );
template<> void fn_007133b0_tree::_Erase( _Nodeptr _X );

// HYPOTHESIS: the library's single-element tree erase, for the tree of the value 0x00571ade
// destroys; the original's key and compare are not shown by the erase.
typedef std::set<fn_00571ade_pair>::_Imp fn_007064b0_tree;
template<> fn_007064b0_tree::iterator fn_007064b0_tree::erase( iterator _P );

// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls.
template<> inline void fn_007064b0_tree::iterator::_Inc()
{
	( (fn_007133b0_tree::iterator *)this )->_Inc();
}

// The database's index of objects by allocator, by the SDK library's names for 0x007061d0,
// 0x007064b0 (its single-element erase) and 0x00706890 (its subtree erase).
typedef std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Imp fn_007061d0_tree;
template<> void fn_007061d0_tree::iterator::_Inc();
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _P );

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
