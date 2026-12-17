// Unit:      unsorted/fn_005C89BE.cpp
// Functions: 0x005c89be to 0x005c8a22, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

// The range erase this destructor calls (0x0055dca2); declared so no copy is made here.
template<> std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::iterator std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::erase( iterator _F, iterator _L );

// The game's out-of-line copy of the library's tree destructor.
// HYPOTHESIS: the key and value are two 4-byte types; the body does not show them, and the
// destructors of the int and long maps are bound to other addresses.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x005fb033.
// FUNCTION: STARFLEETOP 0x005c8a22
template<> std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	// MATCH-ONLY: the original's library kept a per-instance nil node at +0x8 and the size at
	// +0x10; the toolchain's xtree has neither there.
	_Head = 0, *(size_type*)( (char*)this + 0x10 ) = 0;
	_Freenode( *(_Nodeptr*)( (char*)this + 8 ) );
	*(_Nodeptr*)( (char*)this + 8 ) = 0;
}

template class std::map<unsigned long, unsigned long>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line
