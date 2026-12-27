//	fn_006dde80_Iterator.h: a tree iterator's decrement.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dde80_Iterator_h
#define fn_006dde80_Iterator_h 1

// HYPOTHESIS: the iterator of a std::map tree and its decrement (_Dec): the links are at +0, +4 and
// +8, the value at +0xc, the colour (red 0) and the nil flag after it. Its class is not known.
struct fn_006dde80_Node
{
	fn_006dde80_Node* left;
	fn_006dde80_Node* parent;
	fn_006dde80_Node* right;
	char value[0x24];
	char color;
	char isnil;
};

class fn_006dde80_Iterator
{
public:
	fn_006dde80_Node* node;
	void fn_006dde80();
};

#endif
