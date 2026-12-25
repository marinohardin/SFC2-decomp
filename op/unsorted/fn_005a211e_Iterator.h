//	unsorted/fn_005a211e_Iterator.h
//
//	The iterator whose decrement is 0x005a211e (unsorted/fn_005A2000.cpp).
//
#if !defined( fn_005a211e_Iterator_h )
#define fn_005a211e_Iterator_h

// HYPOTHESIS: the iterator of a library map/set whose node has left, parent and right links, a colour
// at +0x444 and an is-nil flag at +0x445; which tree it belongs to is not known.
struct fn_005a211e_Node
{
	fn_005a211e_Node	*m00_left;
	fn_005a211e_Node	*m04_parent;
	fn_005a211e_Node	*m08_right;
	char	m0c_value[0x438];
	char	m444_color;
	char	m445_isnil;
};

class fn_005a211e_Iterator
{
public:
	void fn_005a211e();

	fn_005a211e_Node	*m00_node;
};

#endif
