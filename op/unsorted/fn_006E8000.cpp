// Unit:      unsorted/fn_006E8000.cpp
// Functions: 0x006e8090 to 0x006e8fb0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006CF290_TEXT_MEMBERS
#include "unsorted/fn_006e4ef0_tree.h"
#include "unsorted/fn_006e87b0_object.h"

// MATCH-ONLY: the library's _Tidy, specialized to step a local pointer back to the count byte: the
// original's expanded copies hold that pointer in eax and the count in cl, and with the header's
// body VC6 takes ecx and al.
template<> inline void std::string::_Tidy( bool _Built )
{
	char *_P = _Ptr;
	if( _Built && _P != 0 )
	{
		if( *--_P != 0 )
			--*_P;
		else
			operator delete( _P );
	}
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The library's erase of one node, for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e8090
fn_006e4ef0_tree::iterator fn_006e4ef0_tree::fn_006e8090( iterator where )
{
	node *x;
	node *y = (node *)( where++ )._Ptr;
	node *z = y;
	if( _Left( y ) == mNil )
		x = _Right( y );
	else if( _Right( y ) == mNil )
		x = _Left( y );
	else
		y = _Min( _Right( y ) ), x = _Right( y );
	if( y != z )
	{
		_Parent( _Left( z ) ) = y;
		_Left( y ) = _Left( z );
		if( y == _Right( z ) )
			_Parent( x ) = y;
		else
		{
			_Parent( x ) = _Parent( y );
			_Left( _Parent( y ) ) = x;
			_Right( y ) = _Right( z );
			_Parent( _Right( z ) ) = y;
		}
		if( _Root() == z )
			_Root() = y;
		else if( _Left( _Parent( z ) ) == z )
			_Left( _Parent( z ) ) = y;
		else
			_Right( _Parent( z ) ) = y;
		_Parent( y ) = _Parent( z );
		std::swap( _Color( y ), _Color( z ) );
		y = z;
	}
	else
	{
		_Parent( x ) = _Parent( y );
		if( _Root() == z )
			_Root() = x;
		else if( _Left( _Parent( z ) ) == z )
			_Left( _Parent( z ) ) = x;
		else
			_Right( _Parent( z ) ) = x;
		if( _Lmost() != z )
			;
		else if( _Right( z ) == mNil )
			_Lmost() = _Parent( z );
		else
			_Lmost() = _Min( x );
		if( _Rmost() != z )
			;
		else if( _Left( z ) == mNil )
			_Rmost() = _Parent( z );
		else
			_Rmost() = _Max( x );
	}
	if( _Color( y ) == _Black )
	{
		while( x != _Root() && _Color( x ) == _Black )
			if( x == _Left( _Parent( x ) ) )
			{
				node *w = _Right( _Parent( x ) );
				if( _Color( w ) == _Red )
				{
					_Color( w ) = _Black;
					_Color( _Parent( x ) ) = _Red;
					_Lrotate( _Parent( x ) );
					w = _Right( _Parent( x ) );
				}
				if( _Color( _Left( w ) ) == _Black && _Color( _Right( w ) ) == _Black )
				{
					_Color( w ) = _Red;
					x = _Parent( x );
				}
				else
				{
					if( _Color( _Right( w ) ) == _Black )
					{
						_Color( _Left( w ) ) = _Black;
						_Color( w ) = _Red;
						_Rrotate( w );
						w = _Right( _Parent( x ) );
					}
					_Color( w ) = _Color( _Parent( x ) );
					_Color( _Parent( x ) ) = _Black;
					_Color( _Right( w ) ) = _Black;
					_Lrotate( _Parent( x ) );
					break;
				}
			}
			else
			{
				node *w = _Left( _Parent( x ) );
				if( _Color( w ) == _Red )
				{
					_Color( w ) = _Black;
					_Color( _Parent( x ) ) = _Red;
					_Rrotate( _Parent( x ) );
					w = _Left( _Parent( x ) );
				}
				if( _Color( _Right( w ) ) == _Black && _Color( _Left( w ) ) == _Black )
				{
					_Color( w ) = _Red;
					x = _Parent( x );
				}
				else
				{
					if( _Color( _Left( w ) ) == _Black )
					{
						_Color( _Right( w ) ) = _Black;
						_Color( w ) = _Red;
						_Lrotate( w );
						w = _Left( _Parent( x ) );
					}
					_Color( w ) = _Color( _Parent( x ) );
					_Color( _Parent( x ) ) = _Black;
					_Color( _Left( w ) ) = _Black;
					_Rrotate( _Parent( x ) );
					break;
				}
			}
		_Color( x ) = _Black;
	}
	_Destval( (std::string *)( y + 1 ) );
	_Freenode( y );
	--mSize;
	return where;
}

// Frees a subtree without rebalancing: the library's _Erase for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e8490
void fn_006e4ef0_tree::fn_006e8490( node *root )
{
	for( node *y = root; y != mNil; root = y )
	{
		fn_006e8490( _Right( y ) );
		y = _Left( y );
		std::_Destroy( (std::string *)( root + 1 ) );
		_Freenode( root );
	}
}

// HYPOTHESIS: the library's _Buynode for the same tree: only the node's layout ties it to it.
// FUNCTION: STARFLEETOP 0x006e8500
fn_006e8520_node *fn_006e4ef0_tree::fn_006e8500( fn_006e8520_node *parent, char color )
{
	fn_006e8520_node *n = (fn_006e8520_node *)operator new( sizeof( fn_006e8520_node ) );
	n->_Parent = parent;
	n->_Color = color;
	n->_Isnil = 0;
	return n;
}

// FUNCTION: STARFLEETOP 0x006e8520
void fn_006e8520_owner::fn_006e8520()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e8520_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e8520_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: the handle of a block of bytes, which may be empty; only the data pointer and the size
// of the block are known.
class fn_006e87b0_block
{
public:
	struct data
	{
		char m_00[0x8];
		void* m_08;
		unsigned long m_0c;
	};

	static const void* bytes( const data* block ) { return block ? block->m_08 : 0; }
	static unsigned long size( const data* block ) { return block ? block->m_0c : 0; }

	const void* bytes() const { return bytes( m_00 ); }
	unsigned long size() const { return size( m_00 ); }

	data* m_00;
};

// HYPOTHESIS: the entry's address: empty, or made from the first six bytes of its block.
// FUNCTION: STARFLEETOP 0x006e87b0
fn_006cf2d0_object fn_006e87b0_object::fn_006e87b0() const
{
	fn_006cf2d0_object address;
	const fn_006e87b0_block& block = *(const fn_006e87b0_block *)&m_44[0xc];
	if( block.size() >= 6 )
		address.fn_006cf5a0( block.bytes() );
	return address;
}

// FUNCTION: STARFLEETOP 0x006e8800
int fn_006e8800( unsigned long flags )
{
	return (~flags >> 1) & 1;
}

// FUNCTION: STARFLEETOP 0x006e8810
int fn_006e8810( unsigned long flags )
{
	return (flags & 5) == 0;
}

// HYPOTHESIS: the class is not known; only the two members written here.
class fn_006e8e00_object
{
public:
	void fn_006e8e00();

	char m00[0x8c];
	unsigned char m8c;
	char m8d[0x4f];
	unsigned long mdc;
};

// FUNCTION: STARFLEETOP 0x006e8e00
void fn_006e8e00_object::fn_006e8e00()
{
	m8c = 4;
	mdc = 0x6020837;
}
