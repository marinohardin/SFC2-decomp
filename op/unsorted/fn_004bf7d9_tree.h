//	fn_004bf7d9_tree.h: the map of value objects by name, as 0x004bf7d9 reads it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004bf7d9_tree_h
#define fn_004bf7d9_tree_h 1

#include <functional>
#include <memory>
#include "Tiger/tstring.h"

class tValueBase;

// HYPOTHESIS: the registry's map as 0x004bf7d9 and 0x004bf81a read it: the library tree with its
// nil node held in the object (the layout of fn_00424ea9_map), keyed by tString.
struct fn_004bf7d9_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
		tString key;
		tValueBase* value;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node* n) : fNode(n) {}
		bool operator==(const iterator& other) const { return fNode == other.fNode; }
		node* fNode;
	};
	iterator end() const { return iterator(fHead); }
	unsigned int size() const { return fSize; }
	// HYPOTHESIS: the iterator comes back through the first argument, which is also returned.
	iterator& dc_FindKey(iterator& result, const tString& key) const;
	node* dc_FindLowerBound(const tString& key) const;
	// HYPOTHESIS: the library's find, which 0x00671820 expands.
	iterator find(const tString& key) const
	{
		iterator p = dc_FindLowerBound(key);
		return p == end() || key.mStrCmp(p.fNode->key) < 0 ? end() : p;
	}

	std::allocator<tValueBase*> fAllocator;
	std::less<tString> fCompare;
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

#endif	// fn_004bf7d9_tree_h
