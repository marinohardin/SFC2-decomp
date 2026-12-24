//	fn_00558fc6_Tree.h: the copy of the tree of std::map<std::string, double>, and the subtree copy it calls.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00558fc6_Tree_h
#define fn_00558fc6_Tree_h 1

#include <map>
#include <string>
#include "unsorted/fn_0053aab4_copy.h"

// HYPOTHESIS: a red-black tree of the library's map/set: 0x30-byte nodes with a 0x18-byte,
// 8-byte-aligned value at +0x10, a colour byte at +0x28 and an is-nil byte at +0x29; the head
// node sits at +0x08. The value's members are not known.
struct fn_00558fc6_Value
{
	double m00_data[3];
};

struct fn_00558fc6_Node
{
	fn_00558fc6_Node* m00_left;
	fn_00558fc6_Node* m04_parent;
	fn_00558fc6_Node* m08_right;
	fn_00558fc6_Value m10_value;
	char m28_color;
	char m29_isnil;
};

class fn_00558fc6_Tree
{
public:
	fn_00558fc6_Node* fn_00558fc6(fn_00558fc6_Node* x, fn_00558fc6_Node* parent);

	char m00_pad[0x8];
	fn_00558fc6_Node* m08_head;
};

// HYPOTHESIS: the library's copy of another tree for std::map<std::string, double>, the map whose
// copy constructor and assignment call it (0x0055956e, 0x00559f6e).
// MATCH-ONLY: written as a specialization, as 0x0055fcb2 in unsorted/fn_0055FAE0.cpp.
// FUNCTION: STARFLEETOP 0x00558f02
template<> inline void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Copy( const _Myt& _X )
{
#define FN_COPY( x, p ) ((fn_00558fc6_Tree*)this)->fn_00558fc6((fn_00558fc6_Node*)(x), (fn_00558fc6_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x29, _X, FN_COPY )
#undef FN_COPY
}

#endif // fn_00558fc6_Tree_h
