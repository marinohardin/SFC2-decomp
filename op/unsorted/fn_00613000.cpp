// Unit:      unsorted/fn_00613000.cpp
// Functions: 0x00613240 to 0x00613f80, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE_NODES	// MATCH-ONLY: so that VC6 emits 0x00613280
#include "unsorted/fn_006137d0_Tree.h"
#define fn_0060fd00_tree_ERASE_BODY	// MATCH-ONLY: this unit defines 0x00613280
#include "unsorted/fn_0060fd00_tree.h"
#include <map>
#include <new>
#include "unsorted/Integer.h"
#include "unsorted/fn_00613850_tree.h"
#include "unsorted/fn_00612b50_vector.h"
















// HYPOTHESIS: a map's lower_bound, keyed by an unsigned 32-bit value; the map's types are not known.
class fn_00613240_tree : public std::map<unsigned long, long>::_Imp
{
public:
	iterator	fn_00613240( const unsigned long& key );
};

// HYPOTHESIS: the 0x10-byte element of the vector helpers and the copy below; its type is not known.
struct fn_00613be0_entry
{
	long	m_pad[4];
};

// HYPOTHESIS: the library vector's _Ucopy and _Ufill for those elements.
struct fn_00613be0_vector
{
	fn_00613be0_entry*	fn_00613be0( const fn_00613be0_entry* first, const fn_00613be0_entry* last, fn_00613be0_entry* dest );
	void	fn_00613c30( fn_00613be0_entry* first, unsigned int n, const fn_00613be0_entry& value );
};

// FUNCTION: STARFLEETOP 0x00613240
fn_00613240_tree::iterator fn_00613240_tree::fn_00613240( const unsigned long& key )
{
	return lower_bound( key );
}

// The library's _Erase, under the name the table gives this address.
// FUNCTION: STARFLEETOP 0x00613280
template<> void fn_0060fd00_imp::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Freenode( _X );
	}
}

#include <string.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00613f80_Target.h"
#include "unsorted/tMapTerrain.h"
#include "unsorted/fn_006d2e00_tree.h"

void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V );

// HYPOTHESIS: the library's vector of the string class at 0x0060f640, as far as its insert of n
// copies (0x006132c0) needs it.
// MATCH-ONLY: written out so that 0x006132c0 constructs the elements through 0x00613e50 and
// assigns them through 0x0060f790 under their claimed names.
class fn_006132c0_vector
{
public:
	typedef fn_0060f640_str*	iterator;
	typedef const fn_0060f640_str*	const_iterator;

	void	fn_006132c0( fn_0060f640_str* _P, unsigned int _M, const fn_0060f640_str& _X );
	unsigned int	size() const { return _First == 0 ? 0 : _Last - _First; }

private:
	void	_Destroy( iterator _F, iterator _L )
	{
		for ( ; _F != _L; ++_F )
			_F->~fn_0060f640_str();
	}
	iterator	_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			fn_00613e50( _P, *_F );
		return _P;
	}
	void	_Ufill( iterator _F, unsigned int _N, const fn_0060f640_str& _X )
	{
		for ( ; 0 < _N; --_N, ++_F )
			fn_00613e50( _F, _X );
	}
	static void	assign( iterator _P, const fn_0060f640_str& _X )
	{
		*(CryptoPP::Integer*)_P = *(const CryptoPP::Integer*)&_X;
	}
	static void	fill( iterator _F, iterator _L, const fn_0060f640_str& _X )
	{
		for ( ; _F != _L; ++_F )
			assign( _F, _X );
	}
	static iterator	copy_backward( iterator _F, iterator _L, iterator _P )
	{
		while ( _F != _L )
			assign( --_P, *--_L );
		return _P;
	}

	std::allocator<fn_0060f640_str>	allocator;
	iterator	_First, _Last, _End;
};

// FUNCTION: STARFLEETOP 0x006132c0
void fn_006132c0_vector::fn_006132c0( fn_0060f640_str* _P, unsigned int _M, const fn_0060f640_str& _X )
{
	if ( _End - _Last < _M )
	{
		unsigned int _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: the library's members that the original shares between its trees with 8-byte values,
// by the names their addresses have; declared as specializations, so that VC6 calls them.
typedef std::map< char, long >::_Imp fn_00613b70_tree;
template<> fn_00613b70_tree::_Nodeptr fn_00613b70_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x00613bc0
template<> void fn_00613b70_tree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_00613b70_tree::_Rrotate( _Nodeptr _X );	// 0x006d3d60
template<> void fn_00613b70_tree::iterator::_Dec();	// 0x006d40d0
namespace std {
template<> void _Construct( pair<const long, long>* _P, const pair<const long, long>& _V );	// 0x00692790
}
typedef std::map< long, long >::_Imp fn_006135a0_tree;
template<> fn_006135a0_tree::iterator fn_006135a0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00613920

// MATCH-ONLY: these members are protected, hence the class.
class fn_006135a0_shared : public fn_00613b70_tree
{
public:
	void*	buynode( void* parent, char color ) { return _Buynode( (_Nodeptr)parent, color ); }
	void	lrotate( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	rrotate( void* node ) { _Rrotate( (_Nodeptr)node ); }
};
// MATCH-ONLY: VC6 expands the library's _Insert where insert calls it directly; through this member
// it calls it, as the original does. The reference to the temporary saves a copy of the iterator.
class fn_006135a0_sharedInsert : public fn_006135a0_tree
{
public:
	typedef _Nodeptr	nodeptr;
	const iterator&	insertNode( nodeptr x, nodeptr y, const value_type& value ) { return (const iterator&)_Insert( x, y, value ); }
};

// MATCH-ONLY: the library's insert and, for the multi flag, its _Insert (<xtree>) written out, with
// the shared members above.
// FUNCTION: STARFLEETOP 0x006135a0
template<> fn_006135a0_tree::_Pairib fn_006135a0_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _V.first, _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
	{
		_Nodeptr _Z = (_Nodeptr)( (fn_006135a0_shared *)this )->buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( &_Value( _Z ), _V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
		{
			_Left( _Y ) = _Z;
			if ( _Y == _Head )
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if ( _Y == _Lmost() )
				_Lmost() = _Z;
		}
		else
		{
			_Right( _Y ) = _Z;
			if ( _Y == _Rmost() )
				_Rmost() = _Z;
		}
		for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
			if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
			{
				_Y = _Right( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Right( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						( (fn_006135a0_shared *)this )->lrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006135a0_shared *)this )->rrotate( _Parent( _Parent( _X ) ) );
				}
			}
			else
			{
				_Y = _Left( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Left( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						( (fn_006135a0_shared *)this )->rrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006135a0_shared *)this )->lrotate( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return _Pairib( iterator( _Z ), true );
	}
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return _Pairib( ( (fn_006135a0_sharedInsert *)this )->insertNode( _X, _Y, _V ), true );
	else
		( (fn_00613b70_tree::iterator *)&_P )->_Dec();
	if ( key_compare( _Key( _P._Mynode() ), _V.first ) )
		return _Pairib( ( (fn_006135a0_sharedInsert *)this )->insertNode( _X, _Y, _V ), true );
	return _Pairib( _P, false );
}

// FUNCTION: STARFLEETOP 0x006137d0
void fn_006137d0_Tree::fn_006137d0(fn_006137d0_Node* node)
{
	for (fn_006137d0_Node* y = node; y != Nil(); node = y) {
		fn_006137d0(y->right);
		y = y->left;
		operator delete(node);
	}
}

#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"

// The library's _Erase of the maps that 0x0060fe80 and 0x0060ff40 destroy.
// FUNCTION: STARFLEETOP 0x00613810
void fn_0060fe80_map::fn_00613810( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_00613810( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

// FUNCTION: STARFLEETOP 0x00613850
void fn_00613850_tree::fn_00613850()
{
	_Init();
}

// FUNCTION: STARFLEETOP 0x006138b0
void fn_0060ff40_map::fn_006138b0( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_006138b0( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

// The library vector's _Ufill for tMapTerrain, which copies it as the string class.
// FUNCTION: STARFLEETOP 0x006138f0
template<> void std::vector< tMapTerrain >::_Ufill( iterator _F, size_type _N, const tMapTerrain& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		fn_00613e50( (fn_0060f640_str*)_F, *(const fn_0060f640_str*)&_X );
}

// The library's _Insert (<xtree>) for the map of two longs, which insert (0x006135a0) calls.
// MATCH-ONLY: written as a specialization, so that VC6 calls the shared _Construct (0x00692790) and
// this unit holds the copy.
// FUNCTION: STARFLEETOP 0x00613920
template<> fn_006135a0_tree::iterator fn_006135a0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return iterator( _Z );
}

// MATCH-ONLY: the library tree's members that the original shares between its maps, written out
// under the names their addresses have (fn_00613b70_tree, above).

// FUNCTION: STARFLEETOP 0x00613b70
template<> void fn_00613b70_tree::_Lrotate( _Nodeptr _X )
{
	_Nodeptr _Y = _Right( _X );
	_Right( _X ) = _Left( _Y );
	if ( _Left( _Y ) != _Nil )
		_Parent( _Left( _Y ) ) = _X;
	_Parent( _Y ) = _Parent( _X );
	if ( _X == _Root() )
		_Root() = _Y;
	else if ( _X == _Left( _Parent( _X ) ) )
		_Left( _Parent( _X ) ) = _Y;
	else
		_Right( _Parent( _X ) ) = _Y;
	_Left( _Y ) = _X;
	_Parent( _X ) = _Y;
}

// FUNCTION: STARFLEETOP 0x00613bc0
template<> fn_00613b70_tree::_Nodeptr fn_00613b70_tree::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// FUNCTION: STARFLEETOP 0x00613be0
fn_00613be0_entry* fn_00613be0_vector::fn_00613be0( const fn_00613be0_entry* first, const fn_00613be0_entry* last, fn_00613be0_entry* dest )
{
	for ( ; first != last; ++dest, ++first )
		new ( (void*)dest ) fn_00613be0_entry( *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00613c30
void fn_00613be0_vector::fn_00613c30( fn_00613be0_entry* first, unsigned int n, const fn_00613be0_entry& value )
{
	for ( ; 0 < n; --n, ++first )
		new ( (void*)first ) fn_00613be0_entry( value );
}

// MATCH-ONLY: the library tree's iterator increment, written out so that this unit holds the copy
// the original shares between its trees.
// FUNCTION: STARFLEETOP 0x00613c70
template<> void fn_00613c70_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::copy for CryptoPP::Integer.
// FUNCTION: STARFLEETOP 0x00613cc0
CryptoPP::Integer* fn_00613cc0( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest )
{
	for ( ; first != last; ++dest, ++first )
		*dest = *first;
	return dest;
}

// HYPOTHESIS: the library's std::copy for the 0x10-byte elements. The signature is the one the
// caller 0x00610000 declares, whose element type is not the real one.
// FUNCTION: STARFLEETOP 0x00613d00
unsigned short* fn_00613d00( unsigned short* first, unsigned short* last, unsigned short* dest )
{
	for ( ; first != last; dest += 8, first += 8 )
		*(fn_00613be0_entry*)dest = *(const fn_00613be0_entry*)first;
	return dest;
}

// The library's construct() for CryptoPP::Integer, which copies it as the string class.
namespace std { template<> void _Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V ); }
// FUNCTION: STARFLEETOP 0x00613d40
template<> void std::_Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V )
{
	new ( (void*)_P ) fn_0060f640_str( *(const fn_0060f640_str*)&_V );
}

// HYPOTHESIS: the 0x10-byte element of 0x00612b50's vector: a string and a byte.
struct fn_00613d90_value
{
	fn_0060f640_str	m_00;
	char			m_0c;
};

// HYPOTHESIS: the library allocator construct() instantiation for that element.
// FUNCTION: STARFLEETOP 0x00613d90
void fn_00613d90( fn_00612b50_vector::entry* _P, fn_00612b50_vector::entry* _V )
{
	new ( (void*)_P ) fn_00613d90_value( *(const fn_00613d90_value*)_V );
}

// The library's fill and copy_backward for CryptoPP::Integer.
namespace std
{
template<> void fill( CryptoPP::Integer* _F, CryptoPP::Integer* _L, const CryptoPP::Integer& _X );
template<> CryptoPP::Integer* copy_backward( CryptoPP::Integer* _F, CryptoPP::Integer* _L, CryptoPP::Integer* _X );
}
// FUNCTION: STARFLEETOP 0x00613de0
template<> void std::fill( CryptoPP::Integer* _F, CryptoPP::Integer* _L, const CryptoPP::Integer& _X )
{
	for ( ; _F != _L; ++_F )
		*_F = _X;
}

// FUNCTION: STARFLEETOP 0x00613e10
template<> CryptoPP::Integer* std::copy_backward( CryptoPP::Integer* _F, CryptoPP::Integer* _L, CryptoPP::Integer* _X )
{
	while ( _F != _L )
		*--_X = *--_L;
	return _X;
}

// HYPOTHESIS: the library allocator construct() instantiation for the string class at 0x0060f640.
// FUNCTION: STARFLEETOP 0x00613e50
void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V )
{
	new ( (void*)_P ) fn_0060f640_str( _V );
}

// HYPOTHESIS: the library allocator construct() instantiation for the 0x10-byte elements.
// FUNCTION: STARFLEETOP 0x00613ea0
void fn_00613ea0( fn_00613be0_entry* _P, const fn_00613be0_entry& _V )
{
	new ( (void*)_P ) fn_00613be0_entry( _V );
}

// FUNCTION: STARFLEETOP 0x00613f20
fn_00613f80_Target::fn_00613f80_Target()
{
	m50 = false;
	memset( this, 0, sizeof( *this ) );
	m40 = 0;
	m44 = 0;
	m48 = 0;
	m4c = 0;
	m00 = 0x50;
}

// FUNCTION: STARFLEETOP 0x00613f50
fn_00613f80_Target::fn_00613f80_Target( void* pDesc )
{
	m50 = false;
	memset( this, 0, sizeof( *this ) );
	fn_00613f80( pDesc );
}

// FUNCTION: STARFLEETOP 0x00613f80
fn_00613f80_Target& fn_00613f80_Target::fn_00613f80( void* pDesc )
{
	const fn_00613f80_Target* other = (const fn_00613f80_Target *)pDesc;
	if ( this == other )
		return *this;
	if ( m50 )
	{
		if ( m30 )
		{
			delete m30;
			m30 = 0;
		}
		if ( m34 )
		{
			delete m34;
			m34 = 0;
		}
		m50 = false;
	}
	m00 = other->m00;
	m04 = other->m04;
	m08 = other->m08;
	m18 = other->m18;
	m28 = other->m28;
	m2c = other->m2c;
	m38 = other->m38;
	m3c = other->m3c;
	m40 = other->m40;
	m44 = other->m44;
	m48 = other->m48;
	m4c = other->m4c;
	if ( other->m30 )
	{
		m50 = true;
		unsigned short length = strlen( other->m30 );
		m30 = new char[length + 1];
		strcpy( m30, other->m30 );
	}
	if ( other->m34 )
	{
		m50 = true;
		unsigned short length = strlen( other->m34 );
		m34 = new char[length + 1];
		strcpy( m34, other->m34 );
	}
	return *this;
}

// MATCH-ONLY: never called; with inlining off, uses make VC6 emit the library members above, which
// are protected, hence the classes.
struct fn_emit_006138f0_vector : public std::vector< tMapTerrain >
{
	void	fill( const tMapTerrain& value );
};
struct fn_emit_00613b70_tree : public fn_00613b70_tree
{
	void	use();
};
#pragma inline_depth( 0 )
void fn_emit_006138f0_vector::fill( const tMapTerrain& value ) { _Ufill( 0, 1, value ); }
void fn_emit_00613b70_tree::use() { _Lrotate( _Buynode( 0, 0 ) ); }
void fn_emit_006138f0( fn_emit_006138f0_vector* object, fn_emit_00613b70_tree* tree )
{
	object->fill( tMapTerrain() );
	tree->use();
}
void fn_emit_006135a0( fn_006135a0_tree* tree, const fn_006135a0_tree::value_type& value )
{
	tree->insert( value );
}
#pragma inline_depth()
