//	fn_005ca6ed_map.h: the map whose operator[] is 0x005ca6ed; shared by unsorted/fn_005C9000.cpp
//	and unsorted/fn_005CA000.cpp, which defines its functions.

#if !defined( fn_005ca6ed_map_h )
#define fn_005ca6ed_map_h 1

#include <functional>
#include <map>
#include <vector>

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: a std::map from an id to a vector of pointers, and this is its operator[],
// as 0x005719df is for the database's index.
// HYPOTHESIS: the element and the comparison are types of their own: the vector's copy constructor
// and destructor (0x00571b81, 0x00571a7a) are shared by every vector of pointers, and the map's
// insert (0x005ca812) is another instantiation than 0x005719df's.
class fn_005ca6ed_object;
struct fn_005ca6ed_less : public std::less<long> {};
typedef std::map<long, std::vector<fn_005ca6ed_object*>, fn_005ca6ed_less> fn_005ca6ed_index;
struct fn_005ca6ed_map : public fn_005ca6ed_index {
	fn_005717f7_vector& fn_005ca6ed(const long& key);
};
// Its insert is specialized in unsorted/fn_005CA000.cpp (0x005ca812); declared here, before its first use.
template<> std::_Tree<long, std::pair<const long, std::vector<fn_005ca6ed_object*> >, std::map<long, std::vector<fn_005ca6ed_object*>, fn_005ca6ed_less>::_Kfn, fn_005ca6ed_less, std::allocator<std::vector<fn_005ca6ed_object*> > >::_Pairib std::_Tree<long, std::pair<const long, std::vector<fn_005ca6ed_object*> >, std::map<long, std::vector<fn_005ca6ed_object*>, fn_005ca6ed_less>::_Kfn, fn_005ca6ed_less, std::allocator<std::vector<fn_005ca6ed_object*> > >::insert( const value_type& _V );

#endif
