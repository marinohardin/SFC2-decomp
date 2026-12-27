//	fn_0072be30_Iterator.h: the iterator whose decrement is 0x0072be30, and its node.
// Evidence:  its own function (original class unknown)

#ifndef fn_0072be30_Iterator_h
#define fn_0072be30_Iterator_h 1

// HYPOTHESIS: the iterator of a std::map tree and its decrement (_Dec): the links are at +0, +4 and
// +8, the value at +0xc, the colour (red 0) and the nil flag after it. Its class is not known.
struct fn_0072be30_Node
{
    fn_0072be30_Node* left;
    fn_0072be30_Node* parent;
    fn_0072be30_Node* right;
    char value[0x4c];
    char color;
    char isnil;
};

class fn_0072be30_Iterator
{
public:
    fn_0072be30_Node* node;
    void fn_0072be30();
};

#endif	// fn_0072be30_Iterator_h
