//	fn_00424ea9_map.h: the tree 0x00424ea9 frees.
// Evidence:  its own functions and tAIManager's member at +0x1b90 (original class unknown)

#ifndef fn_00424ea9_map_h
#define fn_00424ea9_map_h 1

// HYPOTHESIS: the same tree layout as fn_00424e71_map, keyed by int with a string value; this frees it.
// tAIManager's constructor (0x005224fd) builds one at +0x1b90 (the two one-byte members at +0 and
// +1, the flag at +0xc cleared) and its destructor (0x00522608) frees it through 0x00424ea9.
struct fn_00424ea9_map
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	class iterator
	{
	public:
		iterator(node* n) : fNode(n) {}
		void fn_0052e144();
		iterator operator++(int) { iterator tmp = *this; fn_0052e144(); return tmp; }
		bool operator!=(const iterator& other) const { return fNode != other.fNode; }
		node* fNode;
	};
	// HYPOTHESIS: an inline destructor; ~tState_SingleCampaignScreen (0x0047c336) calls 0x00424ea9 on
	// its member at +0xd9c as one step of the members' destruction.
	~fn_00424ea9_map() { fn_00424ea9(); }
	iterator fn_00424f9b(iterator first, iterator last);
	void fn_00424ea9();
	void fn_004250ee(node* n);
	iterator fn_0060ac82(iterator it);

	char fPad[4];
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

typedef char fn_00424ea9_map_size_check[ sizeof( fn_00424ea9_map ) == 0x14 ? 1 : -1 ];

#endif // fn_00424ea9_map_h
