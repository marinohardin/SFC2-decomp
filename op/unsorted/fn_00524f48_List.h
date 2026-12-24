//	fn_00524f48_List.h: a list the functions at 0x00524f48 to 0x00524fc5 walk, shared with the
//	unit of 0x005252b0.

#ifndef fn_00524f48_List_h
#define fn_00524f48_List_h 1

// HYPOTHESIS: node of a circular doubly linked list, next at +0, value at +8
struct fn_00524f48_Node {
	fn_00524f48_Node* m_next;
	fn_00524f48_Node* m_prev;
	int m_value;
	unsigned char m_flags;
	short fn_00524fa9();
};

// HYPOTHESIS: list owner with a sentinel node at +4
struct fn_00524f48_List {
	int m_00;
	fn_00524f48_Node* m_head;
	short fn_00524f48(int value);
	short fn_00524f6a(int value);
	bool fn_00524f92(int value);
	int fn_00524fae();
	// HYPOTHESIS: a second list lives at +0x1c, with its element count at +0x20
	int m_08[5];
	fn_00524f48_Node* m_list;
	int m_count;
	bool fn_00524fc5(int value);
};

#endif // fn_00524f48_List_h
