//	fn_004d1fcf_owner.h: the tree of 4-byte values erased by 0x004d1c60 and 0x004d1d6f.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004d1fcf_owner_h
#define fn_004d1fcf_owner_h 1

#include "unsorted/tListIterator_004cf9b3.h"

// HYPOTHESIS: tree links and sentinel inferred from the cleanup routine.
struct fn_004d1fcf_node {
    fn_004d1fcf_node *left;
    fn_004d1fcf_node *parent;
    fn_004d1fcf_node *right;
    void *value;
    char color;	// 0 red, 1 black
    char isnil;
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
		iterator operator++( int ) { iterator tmp = *this; ( (tListIterator_004cf9b3*)this )->fn_00450ce5(); return tmp; }
		bool operator==( const iterator& o ) const { return mPtr == o.mPtr; }
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		fn_004d1fcf_node* mPtr;
	};
	struct result
	{
		result( const iterator& i, bool b ) : first( i ), second( b ) {}
		iterator first;
		bool second;
	};
	void fn_004d1b97();
	iterator fn_004d1bcf( iterator p, void* const& v );
	iterator fn_004d1c60( iterator first, iterator last );
	result fn_004d1cd4( void* const& v );
	iterator fn_004d1d6f( iterator it );
	iterator fn_004d1fff( fn_004d1fcf_node* x, fn_004d1fcf_node* y, void* const& v );
	// The left and the right rotation; the code is shared with other trees.
	void fn_00556fd0( fn_004d1fcf_node* x );
	void fn_00558526( fn_004d1fcf_node* x );
	static fn_004d1fcf_node* _Min( fn_004d1fcf_node* p )
	{
		while( !p->left->isnil )
			p = p->left;
		return p;
	}
	static fn_004d1fcf_node* _Max( fn_004d1fcf_node* p )
	{
		while( !p->right->isnil )
			p = p->right;
		return p;
	}
    bool m0c;
    unsigned int mSize;
};

#endif // fn_004d1fcf_owner_h
