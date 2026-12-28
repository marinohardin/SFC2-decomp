//	unsorted/fn_005bc324_tree.h
//
//	The tree of the sets whose functions are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc324_tree_h )
#define fn_005bc324_tree_h

// HYPOTHESIS: a balanced tree whose insert(_V) is 0x0057f946, returning the
// STL's pair of iterator and bool.
struct fn_005bc324_tree
{
	struct node;
	struct iterator
	{
		node *_Ptr;
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	_Pairib FUN_0057f946(const int &_V);
};

#endif
