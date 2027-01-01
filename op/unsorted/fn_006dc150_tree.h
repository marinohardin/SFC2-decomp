//	fn_006dc150_tree.h: the tree whose range erase unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original file unknown)

#ifndef fn_006dc150_tree_h
#define fn_006dc150_tree_h 1

#include <map>

// MATCH-ONLY: declared as a specialization, so that VC6 calls the range erase (0x006dc150) and emits
// no copy of it. The map is the certificate's at +0x1d8, which holds a word by number: 0x006d4560
// fills it, and 0x006d48e0 compares the words unsigned.
typedef std::map< unsigned long, unsigned short >::_Imp fn_006dc150_tree;
template<> fn_006dc150_tree::iterator fn_006dc150_tree::erase( iterator _F, iterator _L );

#endif	// fn_006dc150_tree_h
