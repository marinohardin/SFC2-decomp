//	fn_006dce50_owner.h: the tree iterator whose step unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dce50_owner_h
#define fn_006dce50_owner_h 1

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dce50_node
{
	fn_006dce50_node* _Left;
	fn_006dce50_node* _Parent;
	fn_006dce50_node* _Right;
	char value[0x48];
	char _Color;
	char _Isnil;
};

class fn_006dce50_owner
{
public:
	void fn_006dce50();

	fn_006dce50_node* _Ptr;
};

#endif	// fn_006dce50_owner_h
