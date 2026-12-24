//	fn_00725570_owner.h: the tree iterator step at 0x00725570.
// Evidence:  its own code and its call in the tree erase 0x0072b7c0 (original class unknown)

#ifndef fn_00725570_owner_h
#define fn_00725570_owner_h 1

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_00725570_node
{
	fn_00725570_node* _Left;
	fn_00725570_node* _Parent;
	fn_00725570_node* _Right;
	char value[0x34];
	char _Color;
	char _Isnil;
};

class fn_00725570_owner
{
public:
	void fn_00725570();

	fn_00725570_node* _Ptr;
};

#endif // fn_00725570_owner_h
