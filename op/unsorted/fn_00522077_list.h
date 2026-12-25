//	fn_00522077_list.h: the list whose insert is 0x00522077 and whose node allocation is 0x005220b1.
// Evidence:  its own functions (original class unknown)

#ifndef fn_00522077_list_h
#define fn_00522077_list_h 1

// HYPOTHESIS: a doubly linked list container whose insert allocates a node, links it before pos and copies the value.
struct fn_00522077_node {
	fn_00522077_node* field_0;
	fn_00522077_node* field_4;
	int field_8;
};

struct fn_00522077_list {
	int field_0;
	int field_4;
	int field_8;
	fn_00522077_node* fn_005220b1(fn_00522077_node* next, fn_00522077_node* prev);
	static void fn_005223af(int* dest, int value);
	void fn_00522077(fn_00522077_node** result, fn_00522077_node* pos, int value);
};

#endif // fn_00522077_list_h
