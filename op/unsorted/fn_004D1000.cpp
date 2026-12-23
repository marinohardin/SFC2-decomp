#include <new>

// HYPOTHESIS: tree links and sentinel inferred from the cleanup routine.
struct fn_004d1fcf_node {
    fn_004d1fcf_node *left;
    fn_004d1fcf_node *parent;
    fn_004d1fcf_node *right;
};
struct fn_004d1fcf_owner {
    void *m00;
    fn_004d1fcf_node *m04;
    fn_004d1fcf_node *m08;
    void fn_004d1fcf(fn_004d1fcf_node *node);
	struct iterator
	{
		iterator() {}
		iterator( fn_004d1fcf_node* p ) : mPtr( p ) {}
		void fn_00450ce5();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		fn_004d1fcf_node* mPtr;
	};
	void fn_004d1b97();
	iterator fn_004d1c60( iterator first, iterator last );
	iterator fn_004d1d6f( iterator it );
    bool m0c;
    unsigned int mSize;
};

// FUNCTION: STARFLEETOP 0x004d1b97
void fn_004d1fcf_owner::fn_004d1b97()
{
	fn_004d1c60( iterator( m04->left ), iterator( m04 ) );
	::operator delete( m04 );
	m04 = 0;
	mSize = 0;
	::operator delete( m08 );
	m08 = 0;
}

// FUNCTION: STARFLEETOP 0x004d1c60
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1c60( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == m04->left && last.mPtr == m04 )
	{
		fn_004d1fcf( m04->parent );
		m04->parent = m08;
		mSize = 0;
		m04->left = m04;
		m04->right = m04;
		first = iterator( m04->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_00450ce5();
			fn_004d1d6f( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004d1fcf
void fn_004d1fcf_owner::fn_004d1fcf(fn_004d1fcf_node *node)
{
    fn_004d1fcf_node *current = node;
    if (node != m08) {
        do {
            fn_004d1fcf(current->right);
            current = current->left;
            operator delete(node);
            node = current;
        } while (current != m08);
    }
}
