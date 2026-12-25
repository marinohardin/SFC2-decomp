//	fn_0045cabb_map.h: the specialization of std::map<int, int>'s constructor claimed in fn_0045C288.cpp.
// Evidence:  library (STL)

#ifndef fn_0045cabb_map_h
#define fn_0045cabb_map_h 1

#include <map>

template<> std::map<int, int>::map(const std::less<int>&, const std::allocator<int>&);

#endif // fn_0045cabb_map_h
