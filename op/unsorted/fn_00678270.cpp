#include <windows.h>
#include <map>
#include <vector>
#include <utility>
#include "Tiger/tstring.h"
#define fn_00678270_cpp	// tAsset.h: the members of c_00678500
#include "unsorted/tAsset.h"

#include "unsorted/less_ps.h"
#include "unsorted/fn_006d3290_tree.h"	// the shared tree members, by map<char, long>'s names

typedef fn_00675ec0_map::_Imp fn_006782d0_tree;

// MATCH-ONLY: the tree's out-of-line _Insert by its address. VC6 expands the library's own member
// here even when it is declared as a specialization.
struct fn_0067b9f0_tree : public fn_006782d0_tree
{
	iterator fn_0067b9f0( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
};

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

// HYPOTHESIS: the original is an instantiated std::vector<tString> member (its clear-and-free
// code); written here as a plain class because the annotation cannot sit on a template member.
class fn_006785c0_StringVector
{
public:
    int field_0;
    std::pair<const tString, int>* field_4;
    std::pair<const tString, int>* field_8;
    std::pair<const tString, int>* field_C;
    void fn_006785c0();
};

// FUNCTION: STARFLEETOP 0x006785c0
void fn_006785c0_StringVector::fn_006785c0()
{
    std::pair<const tString, int>* end = field_8;
    for (std::pair<const tString, int>* p = field_4; p != end; p = (std::pair<const tString, int>*)((char*)p + 0x30))
        p->~pair();
    operator delete(field_4);
    field_C = field_8 = field_4 = 0;
}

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


















// FUNCTION: STARFLEETOP 0x006786d0
void fn_006786d0_Tree::fn_006786d0(fn_006786d0_Node* node)
{
    for (fn_006786d0_Node* y = node; y != Nil(); node = y) {
        fn_006786d0(y->right);
        y = y->left;
        operator delete(node);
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
