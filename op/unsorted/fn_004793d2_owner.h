//	fn_004793d2_owner.h: the tree iterator stepped back by 0x004793d2.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004793d2_owner_h
#define fn_004793d2_owner_h 1

// HYPOTHESIS: a tree iterator step (_Dec); the owner is unknown, the shape is the only evidence.
struct fn_004793d2_node
{
	fn_004793d2_node* _Left;
	fn_004793d2_node* _Parent;
	fn_004793d2_node* _Right;
	long key;
	long val;
	char _Color;
	char _Isnil;
};

class fn_004793d2_owner
{
public:
	void fn_004793d2();

	fn_004793d2_node* _Ptr;
};

#endif // fn_004793d2_owner_h
