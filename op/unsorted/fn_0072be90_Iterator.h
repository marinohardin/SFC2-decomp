//	fn_0072be90_Iterator.h: the iterator of the directory's map of names, whose _Dec is 0x0072be90.
//	Used by unsorted/fn_0072A000.cpp and unsorted/fn_0072B000.cpp, which defines the function.

#ifndef fn_0072be90_Iterator_h
#define fn_0072be90_Iterator_h 1

// HYPOTHESIS: the iterator of another std::map tree and its decrement, as 0x0072be30 with a
// smaller value. Its class is not known.
struct fn_0072be90_Node
{
    fn_0072be90_Node* left;
    fn_0072be90_Node* parent;
    fn_0072be90_Node* right;
    char value[0x34];
    char color;
    char isnil;
};

class fn_0072be90_Iterator
{
public:
    fn_0072be90_Node* node;
    void fn_0072be90();
};

#endif	// fn_0072be90_Iterator_h
