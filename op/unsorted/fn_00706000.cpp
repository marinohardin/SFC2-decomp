// Unit:      unsorted/fn_00706000.cpp
// Functions: 0x00706010 to 0x00706fe0, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <set>
#include <utility>
#include <vector>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00571ade_pair.h"

// The tree whose iterator's _Inc (0x007133b0) the original shares between its trees.
typedef std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::_Imp fn_007133b0_tree;
template<> void fn_007133b0_tree::iterator::_Inc();

// HYPOTHESIS: the library's single-element tree erase, for the tree of the value 0x00571ade
// destroys; the original's key and compare are not shown by the erase.
typedef std::set<fn_00571ade_pair>::_Imp fn_007064b0_tree;

// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls.
template<> inline void fn_007064b0_tree::iterator::_Inc()
{
	( (fn_007133b0_tree::iterator *)this )->_Inc();
}

// The database's index of objects by allocator, by the SDK library's names for 0x007061d0,
// 0x007064b0 (its single-element erase) and 0x00706890 (its subtree erase).
typedef std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Imp fn_007061d0_tree;
template<> void fn_007061d0_tree::iterator::_Inc();
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _P );

// MATCH-ONLY: the original calls the value's destructor (0x00571ade) directly.
template<> inline void fn_007061d0_tree::_Destval( _Tptr _P )
{
	( (fn_00571ade_pair *)_P )->~fn_00571ade_pair();
}

// The library's range erase of that tree.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007061d0
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: makes VC6 emit the range erase above out of line.
template class std::_Tree<long, std::pair<const long, std::vector<nDatabase::tDatabaseObject*> >, std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Kfn, std::less<long>, std::allocator<std::vector<nDatabase::tDatabaseObject*> > >;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007064b0
template<> fn_007064b0_tree::iterator fn_007064b0_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00706890_Node
{
    fn_00706890_Node* left;
    fn_00706890_Node* parent;
    fn_00706890_Node* right;
    fn_00571ade_pair value;
};

class fn_00706890_Tree
{
public:
    int field_0;
    int field_4;
    fn_00706890_Node* field_8;
    void fn_00706890(fn_00706890_Node* node);
};

// FUNCTION: STARFLEETOP 0x00706890
void fn_00706890_Tree::fn_00706890(fn_00706890_Node* node)
{
    for (fn_00706890_Node* y = node; y != field_8; node = y) {
        fn_00706890(y->right);
        y = y->left;
        node->value.~fn_00571ade_pair();
        operator delete(node);
    }
}

// MATCH-ONLY: the original's copy of the value's destructor (0x0070ca70) carries the name of the storage's
// block map, whose value has the same code.
typedef std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ca70_pair;
template<> inline void fn_007133b0_tree::_Destval( _Tptr _P )
{
	( (fn_0070ca70_pair *)_P )->~fn_0070ca70_pair();
}

// The library's single-element tree erase, for the map from IDs to database objects: the node's value is
// an ID and four bytes (its colour is at +0x20), and the step it calls is that map's (0x007133b0).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00706af0
template<> fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00706fa0_Node
{
    fn_00706fa0_Node* left;
    fn_00706fa0_Node* parent;
    fn_00706fa0_Node* right;
    std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> value;
};

class fn_00706fa0_Tree
{
public:
    int field_0;
    int field_4;
    fn_00706fa0_Node* field_8;
    void fn_00706fa0(fn_00706fa0_Node* node);
};

// FUNCTION: STARFLEETOP 0x00706fa0
void fn_00706fa0_Tree::fn_00706fa0(fn_00706fa0_Node* node)
{
    for (fn_00706fa0_Node* y = node; y != field_8; node = y) {
        fn_00706fa0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}
