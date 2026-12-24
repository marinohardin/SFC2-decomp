#include <algorithm>
#include <new>
#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d216d_iter.h"
#include "unsorted/tListIterator_004cf9b3.h"
#include "unsorted/tObject_0092deb4.h"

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

// HYPOTHESIS: the character sits behind a single-access wrapper at +0x85a4.
// FUNCTION: STARFLEETOP 0x004d16b2
tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > > tObject_0092deb4::fn_004d16b2()
{
	return ((tSingleAccessWrapper< fn_0042a480_object > *)((char *)this + 0x85a4))->Lock();
}

// HYPOTHESIS: the owner is unknown; a second single-access wrapper at +0x85bc, whose element type is
// not recovered (its Lock is 0x0042c709).
class fn_004d16cf_owner
{
public:
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_004d16cf();

	char	pad00[0x85bc];
	tSingleAccessWrapper< std::vector< int > >	m_85bc;
};

// FUNCTION: STARFLEETOP 0x004d16cf
tSingleAccessWrapper< std::vector< int > >::iPtr fn_004d16cf_owner::fn_004d16cf()
{
	return m_85bc.Lock();
}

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

// HYPOTHESIS: the library's unique-key tree insert, as 0x005fb3df, for a 4-byte value; +0xc is its
// multi flag, 0x004d216d the iterator's decrement and 0x004d1fff the insert step.
// FUNCTION: STARFLEETOP 0x004d1cd4
fn_004d1fcf_owner::result fn_004d1fcf_owner::fn_004d1cd4( void* const& v )
{
	fn_004d1fcf_node* x = m04->parent;
	fn_004d1fcf_node* y = m04;
	bool less = true;
	while( x != m08 )
	{
		y = x;
		less = v < x->value;
		x = less ? x->left : x->right;
	}
	if( m0c )
		return result( fn_004d1fff( x, y, v ), true );
	iterator p = iterator( y );
	if( !less )
		;
	else if( p.mPtr == m04->left )
		return result( fn_004d1fff( x, y, v ), true );
	else
		( (fn_004d216d_iter*)&p )->fn_004d216d();
	if( p.mPtr->value < v )
		return result( fn_004d1fff( x, y, v ), true );
	return result( p, false );
}

// HYPOTHESIS: the library's single-element tree erase, as 0x0055820c, for a 4-byte value.
// FUNCTION: STARFLEETOP 0x004d1d6f
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1d6f( iterator it )
{
	fn_004d1fcf_node* x;
	fn_004d1fcf_node* y = ( it++ ).mPtr;
	fn_004d1fcf_node* z = y;
	if( y->left == m08 )
		x = y->right;
	else if( y->right == m08 )
		x = y->left;
	else
		y = _Min( y->right ), x = y->right;
	if( y != z )
	{
		z->left->parent = y;
		y->left = z->left;
		if( y == z->right )
			x->parent = y;
		else
		{
			x->parent = y->parent;
			y->parent->left = x;
			y->right = z->right;
			z->right->parent = y;
		}
		if( m04->parent == z )
			m04->parent = y;
		else if( z->parent->left == z )
			z->parent->left = y;
		else
			z->parent->right = y;
		y->parent = z->parent;
		std::swap( y->color, z->color );
		y = z;
	}
	else
	{
		x->parent = y->parent;
		if( m04->parent == z )
			m04->parent = x;
		else if( z->parent->left == z )
			z->parent->left = x;
		else
			z->parent->right = x;
		if( m04->left != z )
			;
		else if( z->right == m08 )
			m04->left = z->parent;
		else
			m04->left = _Min( x );
		if( m04->right != z )
			;
		else if( z->left == m08 )
			m04->right = z->parent;
		else
			m04->right = _Max( x );
	}
	if( y->color == 1 )
	{
		while( x != m04->parent && x->color == 1 )
			if( x == x->parent->left )
			{
				fn_004d1fcf_node* w = x->parent->right;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00556fd0( x->parent );
					w = x->parent->right;
				}
				if( w->left->color == 1 && w->right->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if( w->right->color == 1 )
					{
						w->left->color = 1;
						w->color = 0;
						fn_00558526( w );
						w = x->parent->right;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->right->color = 1;
					fn_00556fd0( x->parent );
					break;
				}
			}
			else
			{
				fn_004d1fcf_node* w = x->parent->left;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00558526( x->parent );
					w = x->parent->left;
				}
				if( w->right->color == 1 && w->left->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if( w->left->color == 1 )
					{
						w->right->color = 1;
						w->color = 0;
						fn_00556fd0( w );
						w = x->parent->left;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->left->color = 1;
					fn_00558526( x->parent );
					break;
				}
			}
		x->color = 1;
	}
	::operator delete( y );
	--mSize;
	return it;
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

void fn_004d2206( unsigned long* dst, unsigned long* src );

// HYPOTHESIS: the library's tree insert step (link and rebalance), as 0x004c6f38, for that value.
// FUNCTION: STARFLEETOP 0x004d1fff
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1fff( fn_004d1fcf_node* x, fn_004d1fcf_node* y, void* const& v )
{
	fn_004d1fcf_node* z = (fn_004d1fcf_node*)::operator new( sizeof( fn_004d1fcf_node ) );
	z->parent = y;
	z->color = 0;
	z->isnil = 0;
	z->left = m08;
	z->right = m08;
	fn_004d2206( (unsigned long*)&z->value, (unsigned long*)&v );
	++mSize;
	if( y == m04 || x != m08 || v < y->value )
	{
		y->left = z;
		if( y == m04 )
		{
			m04->parent = z;
			m04->right = z;
		}
		else if( y == m04->left )
			m04->left = z;
	}
	else
	{
		y->right = z;
		if( y == m04->right )
			m04->right = z;
	}
	for( x = z; x != m04->parent && x->parent->color == 0; )
		if( x->parent == x->parent->parent->left )
		{
			y = x->parent->parent->right;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->right )
				{
					x = x->parent;
					fn_00556fd0( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526( x->parent->parent );
			}
		}
		else
		{
			y = x->parent->parent->left;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->left )
				{
					x = x->parent;
					fn_00558526( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0( x->parent->parent );
			}
		}
	m04->parent->color = 1;
	return iterator( z );
}
