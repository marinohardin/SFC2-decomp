//	fn_006dced0_owner.h: the tree iterator whose step unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dced0_owner_h
#define fn_006dced0_owner_h 1

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dced0_node
{
	fn_006dced0_node* _Left;
	fn_006dced0_node* _Parent;
	fn_006dced0_node* _Right;
	char value[0x28];
	char _Color;
	char _Isnil;
};

class fn_006dced0_owner
{
public:
	void fn_006dced0();

	fn_006dced0_node* _Ptr;
};

#endif	// fn_006dced0_owner_h
