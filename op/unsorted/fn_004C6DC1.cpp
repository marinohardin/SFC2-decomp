// HYPOTHESIS: tree and node layouts are inferred; original class names are unknown.
struct Node_004c6dc1 {
    Node_004c6dc1* left;
    Node_004c6dc1* parent;
    Node_004c6dc1* right;
};
class Tree_004c6dc1 {
public:
    void* unused;
    Node_004c6dc1* head;
    Node_004c6dc1* nil;
    void fn_004c6f08(Node_004c6dc1* node);
	struct iterator
	{
		iterator() {}
		iterator( Node_004c6dc1* p ) : mPtr( p ) {}
		void fn_005ea7c6();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		Node_004c6dc1* mPtr;
	};
	iterator fn_004c6df9( iterator first, iterator last );
	iterator fn_005d6c06( iterator it );
    bool multi;
    unsigned int mSize;
};

// FUNCTION: STARFLEETOP 0x004c6df9
Tree_004c6dc1::iterator Tree_004c6dc1::fn_004c6df9( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == head->left && last.mPtr == head )
	{
		fn_004c6f08( head->parent );
		head->parent = nil;
		mSize = 0;
		head->left = head;
		head->right = head;
		first = iterator( head->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_005ea7c6();
			fn_005d6c06( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004c6f08
void Tree_004c6dc1::fn_004c6f08(Node_004c6dc1* node)
{
    Node_004c6dc1* current = node;
    if (node != nil) {
        do {
            fn_004c6f08(current->right);
            current = current->left;
            operator delete(node);
            node = current;
        } while (current != nil);
    }
}
