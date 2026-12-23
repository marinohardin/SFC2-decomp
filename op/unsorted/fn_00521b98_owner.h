//	fn_00521b98_owner.h: the circular list walked by 0x00521b98 and its payload.
// Evidence:  accesses (original names and file unknown)

#ifndef fn_00521b98_owner_h
#define fn_00521b98_owner_h 1

// HYPOTHESIS: a circular list owner; the node holds a next link, a previous link and a payload at +8
struct fn_00521b98_payload {
	char data0[4];
	int field_4;
	char data1[8];
	// HYPOTHESIS: a vector of index pairs from +0xc (its allocator byte, first, last, end).
	struct IndexPair {
		int field_0;
		int field_4;
	};
	IndexPair* field_10;
	IndexPair* field_14;
	IndexPair* field_18;
	float field_1c;
	float field_20;
	int field_24;
	char data2[4];
	fn_00521b98_payload** field_2c;
	fn_00521b98_payload** field_30;
};

struct fn_00521b98_node {
	fn_00521b98_node* next;
	fn_00521b98_node* prev;
	fn_00521b98_payload payload;
};

struct fn_00521b98_owner {
	void fn_00521b98(fn_00521b98_owner* o);
	void fn_00521bc8(fn_00521b98_payload* p);
	int field_0;
	fn_00521b98_node* head;
};

#endif // fn_00521b98_owner_h
