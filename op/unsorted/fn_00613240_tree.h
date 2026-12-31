//	fn_00613240_tree.h: the tree whose lower bound by an unsigned long key is 0x00613240.

#ifndef fn_00613240_tree_h
#define fn_00613240_tree_h 1

#include <map>

// HYPOTHESIS: a map's lower_bound, keyed by an unsigned 32-bit value; the map's types are not known.
class fn_00613240_tree : public std::map<unsigned long, long>::_Imp
{
public:
	iterator	fn_00613240( const unsigned long& key );
};

#endif // fn_00613240_tree_h
