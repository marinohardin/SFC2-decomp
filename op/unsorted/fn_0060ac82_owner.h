//	fn_0060ac82_owner.h: the single-element erase of std::map<int, int> (0x0060ac82).
//	Used by unsorted/fn_005FB000.cpp and unsorted/fn_005fb1e5_erase.h.

#ifndef fn_0060ac82_owner_h
#define fn_0060ac82_owner_h 1

#include <map>

// MATCH-ONLY: the library member claimed at 0x0060ac82, by a name of its own: named as the library's, VC6 would emit a second copy here.
typedef std::map<int, int>::_Imp fn_005fb1e5_tree;
struct fn_0060ac82_owner { fn_005fb1e5_tree::iterator fn_0060ac82( fn_005fb1e5_tree::iterator _P ); };

#endif
