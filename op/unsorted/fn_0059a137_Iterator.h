//	fn_0059a137_Iterator.h: the node and the iterator whose decrement is 0x0059a137.
// Evidence:  its use by unsorted/fn_00599000.cpp and unsorted/fn_0059A000.cpp (original class unknown)

#ifndef fn_0059a137_Iterator_h
#define fn_0059a137_Iterator_h 1

// HYPOTHESIS: a red-black tree node with a 0x5c-byte value and its iterator; not identified.
struct fn_0059a137_Node
{
	fn_0059a137_Node	*m00_left;
	fn_0059a137_Node	*m04_parent;
	fn_0059a137_Node	*m08_right;
	char	m0c_value[0x5c];
	char	m68_color;
	char	m69_isnil;
};

class fn_0059a137_Iterator
{
public:
	void fn_0059a137();

	fn_0059a137_Node	*m00_node;
};

#endif // fn_0059a137_Iterator_h
