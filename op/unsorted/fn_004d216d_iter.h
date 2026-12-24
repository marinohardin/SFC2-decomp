//	fn_004d216d_iter.h: the tree iterator stepped back by 0x004d216d.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004d216d_iter_h
#define fn_004d216d_iter_h 1

// HYPOTHESIS: a red-black tree iterator step (operator-- of a set iterator); node layout from the exe.
struct fn_004d216d_node
{
    fn_004d216d_node* m00;
    fn_004d216d_node* m04;
    fn_004d216d_node* m08;
    unsigned long m0c;
    char m10;
    char m11;
};

struct fn_004d216d_iter
{
    fn_004d216d_node* m00;
    void fn_004d216d();
};

#endif // fn_004d216d_iter_h
