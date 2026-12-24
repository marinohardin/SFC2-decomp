// Unit:      unsorted/fn_0072B000.cpp
// Functions: 0x0072b0b0 to 0x0072bef0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>

#include "unsorted/fn_0072aa40_tree.h"
#include "unsorted/fn_00725570_owner.h"

// MATCH-ONLY: the library's tree helpers, which the original expanded in the erase below.
static inline fn_0072aa40_tree::node* fn_0072b0b0_Min( fn_0072aa40_tree::node* p )
{
	while ( !p->left->isnil )
		p = p->left;
	return p;
}

static inline fn_0072aa40_tree::node* fn_0072b0b0_Max( fn_0072aa40_tree::node* p )
{
	while ( !p->right->isnil )
		p = p->right;
	return p;
}

static inline void fn_0072b0b0_Lrotate( fn_0072aa40_tree* tree, fn_0072aa40_tree::node* x )
{
	fn_0072aa40_tree::node* y = x->right;
	x->right = y->left;
	if ( y->left != tree->m_nil )
		y->left->parent = x;
	y->parent = x->parent;
	if ( x == tree->m_head->parent )
		tree->m_head->parent = y;
	else if ( x == x->parent->left )
		x->parent->left = y;
	else
		x->parent->right = y;
	y->left = x;
	x->parent = y;
}

static inline void fn_0072b0b0_Rrotate( fn_0072aa40_tree* tree, fn_0072aa40_tree::node* x )
{
	fn_0072aa40_tree::node* y = x->left;
	x->left = y->right;
	if ( y->right != tree->m_nil )
		y->right->parent = x;
	y->parent = x->parent;
	if ( x == tree->m_head->parent )
		tree->m_head->parent = y;
	else if ( x == x->parent->right )
		x->parent->right = y;
	else
		x->parent->left = y;
	y->right = x;
	x->parent = y;
}

// HYPOTHESIS: the library's single-element tree erase, for that tree; colour 0 is red, 1 black.
// FUNCTION: STARFLEETOP 0x0072b0b0
fn_0072aa40_tree::iterator fn_0072aa40_tree::fn_0072b0b0( iterator where )
{
	node* x;
	node* y = ( where++ ).m_node;
	node* z = y;
	if ( y->left == m_nil )
		x = y->right;
	else if ( y->right == m_nil )
		x = y->left;
	else
		y = fn_0072b0b0_Min( y->right ), x = y->right;
	if ( y != z )
	{
		z->left->parent = y;
		y->left = z->left;
		if ( y == z->right )
			x->parent = y;
		else
		{
			x->parent = y->parent;
			y->parent->left = x;
			y->right = z->right;
			z->right->parent = y;
		}
		if ( m_head->parent == z )
			m_head->parent = y;
		else if ( z->parent->left == z )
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
		if ( m_head->parent == z )
			m_head->parent = x;
		else if ( z->parent->left == z )
			z->parent->left = x;
		else
			z->parent->right = x;
		if ( m_head->left != z )
			;
		else if ( z->right == m_nil )
			m_head->left = z->parent;
		else
			m_head->left = fn_0072b0b0_Min( x );
		if ( m_head->right != z )
			;
		else if ( z->left == m_nil )
			m_head->right = z->parent;
		else
			m_head->right = fn_0072b0b0_Max( x );
	}
	if ( y->color == 1 )
	{
		while ( x != m_head->parent && x->color == 1 )
			if ( x == x->parent->left )
			{
				node* w = x->parent->right;
				if ( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_0072b0b0_Lrotate( this, x->parent );
					w = x->parent->right;
				}
				if ( w->left->color == 1 && w->right->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if ( w->right->color == 1 )
					{
						w->left->color = 1;
						w->color = 0;
						fn_0072b0b0_Rrotate( this, w );
						w = x->parent->right;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->right->color = 1;
					fn_0072b0b0_Lrotate( this, x->parent );
					break;
				}
			}
			else
			{
				node* w = x->parent->left;
				if ( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_0072b0b0_Rrotate( this, x->parent );
					w = x->parent->left;
				}
				if ( w->right->color == 1 && w->left->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if ( w->left->color == 1 )
					{
						w->right->color = 1;
						w->color = 0;
						fn_0072b0b0_Lrotate( this, w );
						w = x->parent->left;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->left->color = 1;
					fn_0072b0b0_Rrotate( this, x->parent );
					break;
				}
			}
		x->color = 1;
	}
	y->value.fn_0072a330();
	operator delete( y );
	--m_size;
	return where;
}

// HYPOTHESIS: the value the call at 0x0072a330 destroys; its class is not known.
struct fn_0072a330_Value
{
    void fn_0072a330();
};

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_0072b510_Node
{
    fn_0072b510_Node* left;
    fn_0072b510_Node* parent;
    fn_0072b510_Node* right;
    fn_0072a330_Value value;
};

class fn_0072b510_Tree
{
public:
    int field_0;
    int field_4;
    fn_0072b510_Node* field_8;
    void fn_0072b510(fn_0072b510_Node* node);
};

// FUNCTION: STARFLEETOP 0x0072b510
void fn_0072b510_Tree::fn_0072b510(fn_0072b510_Node* node)
{
    for (fn_0072b510_Node* y = node; y != field_8; node = y) {
        fn_0072b510(y->right);
        y = y->left;
        node->value.fn_0072a330();
        operator delete(node);
    }
}

#include "unsorted/fn_0072bba0_Tree.h"

// HYPOTHESIS: the library's single-element tree erase, for the tree of that value; the original's
// key and compare are not shown by the erase.
typedef std::set<fn_0072a340_Value>::_Imp fn_0072b7c0_tree;

// MATCH-ONLY: its iterator's _Inc, by the name of the original's copy.
template<> inline void fn_0072b7c0_tree::iterator::_Inc()
{
	( (fn_00725570_owner *)this )->fn_00725570();
}

// MATCH-ONLY: the value's destructor, by the name its other callers use.
template<> inline void fn_0072b7c0_tree::_Destval( _Tptr _P )
{
	_P->fn_0072a340();
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0072b7c0
template<> fn_0072b7c0_tree::iterator fn_0072b7c0_tree::erase( iterator _P )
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



// FUNCTION: STARFLEETOP 0x0072bba0
void fn_0072bba0_Tree::fn_0072bba0(fn_0072bba0_Node* node)
{
    for (fn_0072bba0_Node* y = node; y != field_8; node = y) {
        fn_0072bba0(y->right);
        y = y->left;
        node->value.fn_0072a340();
        operator delete(node);
    }
}

// HYPOTHESIS: the iterator of a std::map tree and its decrement (_Dec): the links are at +0, +4 and
// +8, the value at +0xc, the colour (red 0) and the nil flag after it. Its class is not known.
struct fn_0072be30_Node
{
    fn_0072be30_Node* left;
    fn_0072be30_Node* parent;
    fn_0072be30_Node* right;
    char value[0x4c];
    char color;
    char isnil;
};

class fn_0072be30_Iterator
{
public:
    fn_0072be30_Node* node;
    void fn_0072be30();
};

// FUNCTION: STARFLEETOP 0x0072be30
void fn_0072be30_Iterator::fn_0072be30()
{
    if (node->color == 0 && node->parent->parent == node)
        node = node->right;
    else if (!node->left->isnil) {
        fn_0072be30_Node* y = node->left;
        while (!y->right->isnil)
            y = y->right;
        node = y;
    }
    else {
        fn_0072be30_Node* y;
        while (node == (y = node->parent)->left)
            node = y;
        node = y;
    }
}

// HYPOTHESIS: the iterator of another std::map tree and its decrement, as 0x0072be30 with a
// smaller value. Its class is not known.
struct fn_0072be90_Node
{
    fn_0072be90_Node* left;
    fn_0072be90_Node* parent;
    fn_0072be90_Node* right;
    char value[0x34];
    char color;
    char isnil;
};

class fn_0072be90_Iterator
{
public:
    fn_0072be90_Node* node;
    void fn_0072be90();
};

// FUNCTION: STARFLEETOP 0x0072be90
void fn_0072be90_Iterator::fn_0072be90()
{
    if (node->color == 0 && node->parent->parent == node)
        node = node->right;
    else if (!node->left->isnil) {
        fn_0072be90_Node* y = node->left;
        while (!y->right->isnil)
            y = y->right;
        node = y;
    }
    else {
        fn_0072be90_Node* y;
        while (node == (y = node->parent)->left)
            node = y;
        node = y;
    }
}

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

#include "unsorted/fn_0072a3d0_tree.h"

// The SDK's inline tOptex members, as in unsorted/fn_0072C000.cpp; Optex.h declares them only. The
// wrapper destructor below expands all three.
// MATCH-ONLY: optimized for size, so that the copies VC6 emits here are the exe's own
// (0x004296c8, 0x00429785, 0x004297fa). The functions that expand them keep the unit's flags.
#pragma optimize( "s", on )
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}
#pragma optimize( "", on )

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: the class whose pointer the wrapper at 0x0072bef0 holds; its destructor is the call
// to 0x0072a3d0, by the name the symbol table gives that function.
class fn_0072bef0_pointee : public fn_0072a3d0_tree
{
public:
	~fn_0072bef0_pointee() { fn_0072a3d0(); }
};

typedef tSingleAccessWrapper< fn_0072bef0_pointee > fn_0072bef0_wrapper;

// MATCH-ONLY: written as a specialization so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x0072bef0
template<> tSingleAccessWrapper< fn_0072bef0_pointee >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_0072bef0( fn_0072bef0_wrapper* wrapper )
{
	wrapper->~fn_0072bef0_wrapper();
}
