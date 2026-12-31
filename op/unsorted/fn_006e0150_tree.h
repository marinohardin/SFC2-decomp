//	fn_006e0150_tree.h: the tree whose constructor (STARFLEETOP 0x006e0150) sits in unsorted/fn_006E0000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e0150_tree_h
#define fn_006e0150_tree_h 1

#include <map>

// HYPOTHESIS: the tree of a std::map with 8-byte values; its key and value types are not known, so
// it is written on a stand-in's tree.
typedef std::map<unsigned long, unsigned long>::_Imp fn_006e0150_base;

class fn_006e0150_tree : public fn_006e0150_base
{
public:
	fn_006e0150_tree(const std::less<unsigned long>& pred, bool multi, const std::allocator<unsigned long>& al);
#ifdef FN_005D9200_OBJECT_CONSTRUCTOR	// MATCH-ONLY: declared, so that the unit of 0x006de820 emits no copy of the library's
	~fn_006e0150_tree();
#endif
};

#endif	// fn_006e0150_tree_h
