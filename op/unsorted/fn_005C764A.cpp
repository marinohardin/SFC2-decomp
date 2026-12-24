// Unit:      unsorted/fn_005C764A.cpp

#include <algorithm>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// HYPOTHESIS: a tree container's teardown (head at +4, nil at +8, size at +0x10); neither the
// class nor the node's value type is known. The node's links are at +0 and +8, its value at +0xc.
// HYPOTHESIS: 0x005c7214, called on the value before the node is freed, is the value's teardown.
class fn_005c764f_Value
{
public:
	void fn_005c7214();
};

struct fn_005c764f_Node
{
	fn_005c764f_Node* left;
	fn_005c764f_Node* parent;
	fn_005c764f_Node* right;
	fn_005c764f_Value value;
};

class fn_005c764f_Tree
{
public:
	class iterator
	{
	public:
		iterator() {}
		iterator(fn_005c764f_Node* node) : ptr(node) {}
		void fn_005c7249();
		iterator operator++(int) { iterator tmp = *this; fn_005c7249(); return tmp; }
		bool operator==(const iterator& other) const { return ptr == other.ptr; }
		bool operator!=(const iterator& other) const { return !(*this == other); }
		fn_005c764f_Node* ptr;
	};

	iterator begin() { return iterator(head->left); }
	iterator end() { return iterator(head); }
	iterator fn_005c7687(iterator first, iterator last);
	iterator fn_005c76fb(iterator where);
	void fn_005c764f();
	void fn_00556fd0(fn_005c764f_Node* node);
	void fn_00558526(fn_005c764f_Node* node);
	void fn_005c7966(fn_005c764f_Node* node);

	int field_00;
	fn_005c764f_Node* head;
	fn_005c764f_Node* nil;
	int field_0c;
	int size;
};

// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x75).
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x75 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x75 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x005c764f
void fn_005c764f_Tree::fn_005c764f()
{
	fn_005c7687(begin(), end());
	::operator delete(head);
	head = 0, size = 0;
	::operator delete(nil);
	nil = 0;
}

// HYPOTHESIS: the range erase of the same tree: 0x005c7249 steps an iterator, 0x005c76fb erases one.
// FUNCTION: STARFLEETOP 0x005c7687
fn_005c764f_Tree::iterator fn_005c764f_Tree::fn_005c7687(iterator first, iterator last)
{
	if (size == 0 || first != begin() || last != end())
	{
		while (first != last)
			fn_005c76fb(first++);
		return first;
	}
	else
	{
		fn_005c7966(head->parent);
		head->parent = nil, size = 0;
		head->left = head, head->right = head;
		return begin();
	}
}

// HYPOTHESIS: the library's single-element tree erase, for this tree.
// MATCH-ONLY: the colour is a byte at +0x74 (red 0, black 1) and a node's nil flag is at +0x75.
// FUNCTION: STARFLEETOP 0x005c76fb
fn_005c764f_Tree::iterator fn_005c764f_Tree::fn_005c76fb(iterator where)
{
	fn_005c764f_Node* _X;
	fn_005c764f_Node* _Y = ( where++ ).ptr;
	fn_005c764f_Node* _Z = _Y;
	if ( _Y->left == nil )
		_X = _Y->right;
	else if ( _Y->right == nil )
		_X = _Y->left;
	else
		_Y = fn_TreeMin( _Y->right ), _X = _Y->right;
	if ( _Y != _Z )
	{
		_Z->left->parent = _Y;
		_Y->left = _Z->left;
		if ( _Y == _Z->right )
			_X->parent = _Y;
		else
		{
			_X->parent = _Y->parent;
			_Y->parent->left = _X;
			_Y->right = _Z->right;
			_Z->right->parent = _Y;
		}
		if ( head->parent == _Z )
			head->parent = _Y;
		else if ( _Z->parent->left == _Z )
			_Z->parent->left = _Y;
		else
			_Z->parent->right = _Y;
		_Y->parent = _Z->parent;
		std::swap( *( (char*)_Y + 0x74 ), *( (char*)_Z + 0x74 ) );
		_Y = _Z;
	}
	else
	{
		_X->parent = _Y->parent;
		if ( head->parent == _Z )
			head->parent = _X;
		else if ( _Z->parent->left == _Z )
			_Z->parent->left = _X;
		else
			_Z->parent->right = _X;
		if ( head->left != _Z )
			;
		else if ( _Z->right == nil )
			head->left = _Z->parent;
		else
			head->left = fn_TreeMin( _X );
		if ( head->right != _Z )
			;
		else if ( _Z->left == nil )
			head->right = _Z->parent;
		else
			head->right = fn_TreeMax( _X );
	}
	if ( *( (char*)_Y + 0x74 ) == 1 )
	{
		for ( ; _X != head->parent && *( (char*)_X + 0x74 ) == 1; _X = _X->parent )
			if ( _X == _X->parent->left )
			{
				fn_005c764f_Node* _W = _X->parent->right;
				if ( *( (char*)_W + 0x74 ) == 0 )
				{
					*( (char*)_W + 0x74 ) = 1;
					*( (char*)_X->parent + 0x74 ) = 0;
					fn_00556fd0( _X->parent );
					_W = _X->parent->right;
				}
				if ( *( (char*)_W->left + 0x74 ) == 1 && *( (char*)_W->right + 0x74 ) == 1 )
				{
					*( (char*)_W + 0x74 ) = 0;
					continue;
				}
				else if ( *( (char*)_W->right + 0x74 ) == 1 )
				{
					*( (char*)_W->left + 0x74 ) = 1;
					*( (char*)_W + 0x74 ) = 0;
					fn_00558526( _W );
					_W = _X->parent->right;
				}
				*( (char*)_W + 0x74 ) = *( (char*)_X->parent + 0x74 );
				*( (char*)_X->parent + 0x74 ) = 1;
				*( (char*)_W->right + 0x74 ) = 1;
				fn_00556fd0( _X->parent );
				break;
			}
			else
			{
				fn_005c764f_Node* _W = _X->parent->left;
				if ( *( (char*)_W + 0x74 ) == 0 )
				{
					*( (char*)_W + 0x74 ) = 1;
					*( (char*)_X->parent + 0x74 ) = 0;
					fn_00558526( _X->parent );
					_W = _X->parent->left;
				}
				if ( *( (char*)_W->right + 0x74 ) == 1 && *( (char*)_W->left + 0x74 ) == 1 )
				{
					*( (char*)_W + 0x74 ) = 0;
					continue;
				}
				else if ( *( (char*)_W->left + 0x74 ) == 1 )
				{
					*( (char*)_W->right + 0x74 ) = 1;
					*( (char*)_W + 0x74 ) = 0;
					fn_00556fd0( _W );
					_W = _X->parent->left;
				}
				*( (char*)_W + 0x74 ) = *( (char*)_X->parent + 0x74 );
				*( (char*)_X->parent + 0x74 ) = 1;
				*( (char*)_W->left + 0x74 ) = 1;
				fn_00558526( _X->parent );
				break;
			}
		*( (char*)_X + 0x74 ) = 1;
	}
	_Y->value.fn_005c7214();
	::operator delete(_Y);
	--size;
	return where;
}

// FUNCTION: STARFLEETOP 0x005c7966
void fn_005c764f_Tree::fn_005c7966(fn_005c764f_Node* node)
{
	for (fn_005c764f_Node* next = node; next != nil; node = next)
	{
		fn_005c7966(next->right);
		next = next->left;
		node->value.fn_005c7214();
		::operator delete(node);
	}
}

#include "unsorted/fn_005c799e_Object.h"
// The class fn_005c799e_Object is in unsorted/fn_005c799e_Object.h; empty lines keep the line
// numbers.


















// FUNCTION: STARFLEETOP 0x005c799e
fn_005c799e_Object::fn_005c799e_Object()
	: field_00(fn_005d4c97()->DefaultThreadObjectUse())
{
	field_20 = 0;
	field_14 = 50;
	field_18 = 60000;
}

// HYPOTHESIS: the destructor of the object above: the same lock at offset 0, next in the unit.
// It takes and drops the lock once before the lock is destroyed.
// FUNCTION: STARFLEETOP 0x005c79d4
fn_005c799e_Object::~fn_005c799e_Object()
{
	field_00.Enter();
	field_00.Leave();
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: a member of the same object: under a scoped lock on the lock at offset 0 it calls
// the members at 0x005c7baf and 0x005c7a4e.
// FUNCTION: STARFLEETOP 0x005c7a0d
void fn_005c799e_Object::fn_005c7a0d()
{
	tOptex::tGuard guard(&field_00);
	fn_005c7baf();
	fn_005c7a4e();
	guard.Leave();
}

// HYPOTHESIS: a member of the same object: it takes and drops a lock at offset 0, in the same unit.
// FUNCTION: STARFLEETOP 0x005c7baf
void fn_005c799e_Object::fn_005c7baf()
{
	field_00.Enter();
	field_00.Leave();
}

// HYPOTHESIS: a locked read of the word at +0x20, next in the unit after the member above.
// FUNCTION: STARFLEETOP 0x005c7bc0
int fn_005c799e_Object::fn_005c7bc0()
{
	field_00.Enter();
	int value = field_20;
	field_00.Leave();
	return value;
}

// HYPOTHESIS: a locked read of the word at +0x1c, next in the unit after the read of +0x20.
// FUNCTION: STARFLEETOP 0x005c7bd8
int fn_005c799e_Object::fn_005c7bd8()
{
	field_00.Enter();
	int value = field_1c;
	field_00.Leave();
	return value;
}

// HYPOTHESIS: a locked read of the word at +0x18, next in the unit after the read of +0x1c.
// FUNCTION: STARFLEETOP 0x005c7bf0
int fn_005c799e_Object::fn_005c7bf0()
{
	field_00.Enter();
	int value = field_18;
	field_00.Leave();
	return value;
}
