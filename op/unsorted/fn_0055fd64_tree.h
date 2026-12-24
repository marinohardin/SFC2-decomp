//	fn_0055fd64_tree.h: the copy of tVerification's map's tree, and the subtree copy it calls.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0055fd64_tree_h
#define fn_0055fd64_tree_h 1

#include "unsorted/fn_0053aab4_copy.h"
#include "unsorted/fn_005fb14e_tree.h"

// HYPOTHESIS: the tree and the value's members of the subtree copy below are not known, only the
// node's size and the offsets of the value, the colour and the nil flag.
struct fn_0055fd64_Node
{
	fn_0055fd64_Node* m00_left;
	fn_0055fd64_Node* m04_parent;
	fn_0055fd64_Node* m08_right;
	char m0c_value[0x14];
	char m20_color;
	char m21_isnil;
};

class fn_0055fd64_Tree
{
public:
	fn_0055fd64_Node* fn_0055fd64(fn_0055fd64_Node* x, fn_0055fd64_Node* parent);

	char m00_pad[0x8];
	fn_0055fd64_Node* m08_head;
};

// HYPOTHESIS: the library's copy of another tree for tVerification's map.
// MATCH-ONLY: written as a specialization; the nil node, the nil flag (+0x21) and the size are
// where the original's library kept them.
// FUNCTION: STARFLEETOP 0x0055fcb2
template<> inline void fn_0055dd78_tree::_Copy( const _Myt& _X )
{
#define FN_COPY( x, p ) ((fn_0055fd64_Tree*)this)->fn_0055fd64((fn_0055fd64_Node*)(x), (fn_0055fd64_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x21, _X, FN_COPY )
#undef FN_COPY
}

#endif // fn_0055fd64_tree_h
