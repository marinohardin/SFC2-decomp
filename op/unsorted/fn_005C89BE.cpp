// Unit:      unsorted/fn_005C89BE.cpp
// Functions: 0x005c89be to 0x005c8a22, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

// MATCH-ONLY: the tree's range erase (0x0055dca2, unsorted/fn_0055DC6C.cpp) as a member of a class
// of its own: named as the tree's, VC6 would emit a second copy of it here.
typedef std::map<unsigned long, unsigned long>::_Imp fn_005c8a22_tree;

struct fn_0055dca2_owner
{
	fn_005c8a22_tree::iterator fn_0055dca2( fn_005c8a22_tree::iterator _F, fn_005c8a22_tree::iterator _L );
};

// The game's out-of-line copy of the library's tree destructor.
// HYPOTHESIS: the key and value are two 4-byte types; the body does not show them, and the
// destructors of the int and long maps are bound to other addresses.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x005fb033.
// FUNCTION: STARFLEETOP 0x005c8a22
template<> std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::~_Tree()
{
	( (fn_0055dca2_owner*)this )->fn_0055dca2( begin(), end() );
	_Freenode( _Head );
	// MATCH-ONLY: the original's library kept a per-instance nil node at +0x8 and the size at
	// +0x10; the toolchain's xtree has neither there.
	_Head = 0, *(size_type*)( (char*)this + 0x10 ) = 0;
	_Freenode( *(_Nodeptr*)( (char*)this + 8 ) );
	*(_Nodeptr*)( (char*)this + 8 ) = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line, and no other member.
#pragma inline_depth(0)
void fn_005c8a22_use( fn_005c8a22_tree* tree )
{
	tree->fn_005c8a22_tree::~fn_005c8a22_tree();
}
#pragma inline_depth()
