// Unit:      unsorted/fn_005C764A.cpp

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
	void fn_005c7966(fn_005c764f_Node* node);

	int field_00;
	fn_005c764f_Node* head;
	fn_005c764f_Node* nil;
	int field_0c;
	int size;
};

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

// HYPOTHESIS: an object that starts with its lock, holds two settings (50 and 60000) and clears
// a word at +0x20; the class, its member names and the word at +0x1c are not known.
class fn_005c799e_Object
{
public:
	fn_005c799e_Object();
	~fn_005c799e_Object();
	void fn_005c7a0d();
	void fn_005c7a4e();
	void fn_005c7baf();
	int fn_005c7bc0();
	int fn_005c7bd8();
	int fn_005c7bf0();

	tOptex field_00;
	int field_14;
	int field_18;
	int field_1c;
	int field_20;
};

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
