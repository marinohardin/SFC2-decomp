//	fn_006dc5c0_tree.h: the tree whose begin() (STARFLEETOP 0x006dc5c0) the original shares, folded,
//	with every tree of the library. The tree destructors that reach it out of line call it here.

#ifndef fn_006dc5c0_tree_h
#define fn_006dc5c0_tree_h

#pragma once

#include <map>

#include "Common/Database/DatabaseID.h"
#include "Common/Database/Database.h"

// HYPOTHESIS: the members are not known; the class is complete only so that the tree's pair compiles.
class nDatabase::tStreamDatabaseStorage::tBlock
{
};

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_006dc5c0_tree;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_006dc5c0_tree::iterator fn_006dc5c0_tree::begin();

#endif
