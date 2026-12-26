//	fn_00723b90_owner.h: the iterator whose step is 0x00723b90.

#ifndef fn_00723b90_owner_h
#define fn_00723b90_owner_h 1

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_00723b90_node
{
	fn_00723b90_node* _Left;
	fn_00723b90_node* _Parent;
	fn_00723b90_node* _Right;
	char value[0x4c];
	char _Color;
	char _Isnil;
};

class fn_00723b90_owner
{
public:
	void fn_00723b90();

	fn_00723b90_node* _Ptr;
};

#endif	// fn_00723b90_owner_h
