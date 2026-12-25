#include <windows.h>
#include <map>
#include <vector>
#include <utility>
#include "Tiger/tstring.h"
#define fn_00678270_cpp	// tAsset.h: the members of c_00678500
#include "unsorted/tAsset.h"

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
