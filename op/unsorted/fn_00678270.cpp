#include <windows.h>
#include <map>
#include <vector>
#include <utility>
#include "Tiger/tstring.h"
#define fn_00678270_cpp	// tAsset.h: the members of c_00678500
#include "unsorted/tAsset.h"

#include "unsorted/less_ps.h"
#include "unsorted/fn_006d3290_tree.h"	// the shared tree members, by map<char, long>'s names

#include "unsorted/fn_0067b9f0_tree.h"








template<> fn_006782d0_tree::_Pairib fn_006782d0_tree::insert( const value_type& _V );

// MATCH-ONLY: never called; the use makes VC6 emit the specialization below.
void fn_006782d0_emit( fn_006782d0_tree *tree, const fn_006782d0_tree::value_type& value )
{
	tree->insert( value );
}

// The library's insert(const value_type&) (<xtree>), with the first _Insert expanded.
// HYPOTHESIS: the tree is that of the map at 0x00c69280: the key is a tString pointer compared by
// mStrCmp, the value 4 bytes.
// MATCH-ONLY: written as a specialization, with that _Insert written out, so that the members the
// original shares between its trees are called by the names their addresses have.
// FUNCTION: STARFLEETOP 0x006782d0
template<> fn_006782d0_tree::_Pairib fn_006782d0_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
	{
		_Nodeptr _Z = (_Nodeptr)( (tTree_00613bc0_access *)this )->fn_00613bc0( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( (std::pair<const long, long> *)&_Value( _Z ), *(const std::pair<const long, long> *)&_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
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
						( (fn_006d3290_access *)this )->fn_00613b70( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006d3290_access *)this )->fn_006d3d60( _Parent( _Parent( _X ) ) );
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
						( (fn_006d3290_access *)this )->fn_006d3d60( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006d3290_access *)this )->fn_00613b70( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( _Pairib( iterator( _Z ), true ) );
	}
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( ( (fn_0067b9f0_tree *)this )->fn_0067b9f0( _X, _Y, _V ), true ) );
	else
		( (tTree_00613bc0::iterator *)&_P )->_Dec();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( ( (fn_0067b9f0_tree *)this )->fn_0067b9f0( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// FUNCTION: STARFLEETOP 0x00678500
c_00678500::c_00678500()
{
    field_24 = 0;
}

#include "unsorted/fn_006785c0_StringVector.h"











// MATCH-ONLY: never called; it makes VC6 emit 0x006785c0, claimed on the inline member in
// unsorted/fn_006785c0_StringVector.h.
#pragma inline_depth( 0 )
void fn_006785c0_emit( fn_006785c0_StringVector* vector )
{
	vector->fn_006785c0();
}
#pragma inline_depth()


#include "unsorted/twIORequest.h"
#include "unsorted/fn_00678aa0_Tree.h"
#include "unsorted/fn_006dc5c0_tree.h"

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and does not expand them.
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );

// HYPOTHESIS: a library tree whose key and value types are not known. Its _Inc (0x00684840) and
// single erase (0x00684120) are folded with the map of request queues, so its clear is written on
// that map's tree. The tree at 0x00679a30 is of the same shape.
class fn_00678600_TreeImp : public fn_00684120_tree
{
public:
    // MATCH-ONLY: three more levels of inline calls, which put the value's deleting destructor past
    // VC6's inline depth, so that it is called as in the original and not expanded.
    void destroyValue1( _Nodeptr node ) { _Destval( &_Value( node ) ); }
    void destroyValue2( _Nodeptr node ) { destroyValue1( node ); }
    void destroyValue3( _Nodeptr node ) { destroyValue2( node ); }
    // MATCH-ONLY: the library's _Erase and range erase, which the original expanded here.
    void eraseNodes( _Nodeptr root )
    {
        for ( _Nodeptr next = root; next != _Nil; root = next )
        {
            ( (fn_00678aa0_Tree *)this )->fn_00678aa0( (fn_00678aa0_Node *)_Right( next ) );
            next = _Left( next );
            destroyValue3( root );
            _Freenode( root );
        }
    }
    fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
    {
        if ( size() == 0 || first != begin() || last != end() )
        {
            while ( first != last )
                erase( first++ );
            return *(fn_006dc5c0_tree::iterator *)&first;
        }
        else
        {
            eraseNodes( _Root() );
            _Root() = _Nil, _Size = 0;
            _Lmost() = _Head, _Rmost() = _Head;
            // The range erase returns begin(), whose copy is folded between all trees.
            return ( (fn_006dc5c0_tree *)this )->begin();
        }
    }
    // MATCH-ONLY: the library's ~_Tree. Without its nesting of inline calls (_Freenode's among
    // them) VC6 expands the shared begin() too.
    void destroy()
    {
        eraseRange( begin(), end() );
        _Freenode( _Head );
        _Head = 0, _Size = 0;
        _Freenode( _Nil );
        _Nil = 0;
    }
};

class fn_00678600_Tree
{
public:
    int field_0;
    void* field_4;    // the head node
    void* field_8;    // the nil node
    int field_C;
    int field_10;     // the size
    ~fn_00678600_Tree();
};

// FUNCTION: STARFLEETOP 0x00678600
fn_00678600_Tree::~fn_00678600_Tree()
{
    ((fn_00678600_TreeImp *)this)->destroy();
}

#include "unsorted/fn_006786d0_Tree.h"
#include "unsorted/fn_0060fd00_tree.h"


















// FUNCTION: STARFLEETOP 0x006786d0
void fn_006786d0_Tree::fn_006786d0(fn_006786d0_Node* node)
{
    for (fn_006786d0_Node* y = node; y != Nil(); node = y) {
        fn_006786d0(y->right);
        y = y->left;
        operator delete(node);
    }
}

// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x00678710 has it expanded.
template<> inline void fn_0060fd00_imp::iterator::_Inc()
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

// The library's iterator::operator++( int ) (<xtree>).
// FUNCTION: STARFLEETOP 0x00678710
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::iterator::operator++( int )
{
	iterator _Tmp = *this;
	_Inc();
	return ( _Tmp );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_emit_00678710( fn_0060fd00_imp::iterator* it )
{
	( *it )++;
}
#pragma inline_depth()

#include "unsorted/ProjectivePoint.h"
#include "unsorted/fn_00677bd0_Element.h"

namespace std {
// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src );
}

typedef std::vector<CryptoPP::ProjectivePoint> fn_00678770_vector;

// MATCH-ONLY: the library's _Ucopy, _Ufill, _Destroy, fill and copy_backward, which the original
// expands here. Written out, so that this unit emits no copy of those claimed elsewhere.
static inline CryptoPP::ProjectivePoint* fn_00678770_ucopy( const CryptoPP::ProjectivePoint* _F,
    const CryptoPP::ProjectivePoint* _L, CryptoPP::ProjectivePoint* _P )
{
    for ( ; _F != _L; ++_P, ++_F )
        std::_Construct( _P, *_F );
    return _P;
}

static inline void fn_00678770_ufill( CryptoPP::ProjectivePoint* _F, unsigned int _N, const CryptoPP::ProjectivePoint& _X )
{
    for ( ; 0 < _N; --_N, ++_F )
        std::_Construct( _F, _X );
}

static inline void fn_00678770_destroy( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L )
{
    // The element's destructor is folded with this pair's (0x006358d0).
    for ( ; _F != _L; ++_F )
        ( (std::pair<const tString, int>*)_F )->~pair();
}

// HYPOTHESIS: the elements are those of 0x00677bd0, a string and three 4-byte members: the
// assignments copy them so.
static inline void fn_00678770_fill( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L, const CryptoPP::ProjectivePoint& _X )
{
    for ( ; _F != _L; ++_F )
        *(fn_00677bd0_Element*)_F = *(const fn_00677bd0_Element*)&_X;
}

static inline void fn_00678770_copy_backward( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L, CryptoPP::ProjectivePoint* _X )
{
    while ( _F != _L )
        *(fn_00677bd0_Element*)--_X = *(const fn_00677bd0_Element*)--_L;
}

template<> void std::vector<CryptoPP::ProjectivePoint>::insert( CryptoPP::ProjectivePoint* _P, unsigned int _M, const CryptoPP::ProjectivePoint& _X );

// MATCH-ONLY: never called; takes the address of the specialization below so that VC6 emits it.
void fn_00678770_emit( fn_00678770_vector* v, const CryptoPP::ProjectivePoint& x )
{
    void ( fn_00678770_vector::*insert )( CryptoPP::ProjectivePoint*, unsigned int,
        const CryptoPP::ProjectivePoint& ) = &fn_00678770_vector::insert;
    ( v->*insert )( 0, 1, x );
}

// The library's insert of a count of elements (<vector>).
// FUNCTION: STARFLEETOP 0x00678770
template<> void std::vector<CryptoPP::ProjectivePoint>::insert( CryptoPP::ProjectivePoint* _P, unsigned int _M, const CryptoPP::ProjectivePoint& _X )
{
    if ( _End - _Last < _M )
    {
        size_type _N = size() + ( _M < size() ? size() : _M );
        iterator _S = allocator.allocate( _N, (void *)0 );
        iterator _Q = fn_00678770_ucopy( _First, _P, _S );
        fn_00678770_ufill( _Q, _M, _X );
        fn_00678770_ucopy( _P, _Last, _Q + _M );
        fn_00678770_destroy( _First, _Last );
        allocator.deallocate( _First, _End - _First );
        _End = _S + _N;
        _Last = _S + size() + _M;
        _First = _S;
    }
    else if ( _Last - _P < _M )
    {
        fn_00678770_ucopy( _P, _Last, _P + _M );
        fn_00678770_ufill( _Last, _M - ( _Last - _P ), _X );
        fn_00678770_fill( _P, _Last, _X );
        _Last += _M;
    }
    else if ( 0 < _M )
    {
        fn_00678770_ucopy( _Last - _M, _Last, _Last );
        fn_00678770_copy_backward( _P, _Last - _M, _Last );
        fn_00678770_fill( _P, _P + _M, _X );
        _Last += _M;
    }
}

#include "unsorted/fn_00678aa0_Tree.h"


















// FUNCTION: STARFLEETOP 0x00678aa0
void fn_00678aa0_Tree::fn_00678aa0(fn_00678aa0_Node* node)
{
    for (fn_00678aa0_Node* y = node; y != field_8; node = y) {
        fn_00678aa0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}
