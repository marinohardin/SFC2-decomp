#include <new>
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the owning class is unknown; a plain record with a vtable-sized first field
class fn_0055809f_Record
{
public:
	int field_00;
	int field_04;
	char field_08;
	int field_0c;
	int field_10;
	int field_14;
	int field_18;
	int field_1c;
	int field_20;
	fn_0055809f_Record& fn_0055809f(const fn_0055809f_Record* other);
};

// FUNCTION: STARFLEETOP 0x0055809f
fn_0055809f_Record& fn_0055809f_Record::fn_0055809f(const fn_0055809f_Record* other)
{
	field_04 = other->field_04;
	field_08 = other->field_08;
	field_0c = other->field_0c;
	field_10 = other->field_10;
	field_14 = other->field_14;
	field_18 = other->field_18;
	field_1c = other->field_1c;
	field_20 = other->field_20;
	return *this;
}

// HYPOTHESIS: owning class unknown; a container holding two heap blocks
struct fn_005580fe_Node
{
	fn_005580fe_Node* next;
};

struct fn_005580fe_Iterator
{
	fn_005580fe_Node* ptr;
};

class fn_005580fe_Container
{
public:
	int field_00;
	fn_005580fe_Node* field_04;
	int* field_08;
	int field_0c;
	int field_10;
	void fn_005580fe();
	void fn_00558136(fn_005580fe_Iterator* result, fn_005580fe_Iterator first, fn_005580fe_Iterator last);
	void fn_005586d9();
};

// FUNCTION: STARFLEETOP 0x005580fe
void fn_005580fe_Container::fn_005580fe()
{
	fn_005580fe_Iterator result;
	fn_005580fe_Iterator first;
	first.ptr = field_04->next;
	fn_005580fe_Iterator last;
	last.ptr = field_04;
	fn_00558136(&result, first, last);
	delete field_04;
	field_04 = 0;
	field_10 = 0;
	delete field_08;
	field_08 = 0;
}

// HYPOTHESIS: owning class unknown; a tree container, field_08 is the sentinel node
// HYPOTHESIS: the node's value is a (tID, tShip) pair, read through fn_00558621_Pair
struct fn_00558621_Pair
{
	nDatabase::tID first;
	tShip second;
	~fn_00558621_Pair();
};

typedef fn_00558621_Pair fn_005584ee_Value;

struct fn_005584ee_Node
{
	fn_005584ee_Node* left;
	fn_005584ee_Node* up;
	fn_005584ee_Node* right;
	fn_005584ee_Value value;
};

class fn_005584ee_Tree
{
public:
	int field_00;
	int field_04;
	fn_005584ee_Node* field_08;
	void fn_005584ee(fn_005584ee_Node* node);
};

// FUNCTION: STARFLEETOP 0x005584ee
void fn_005584ee_Tree::fn_005584ee(fn_005584ee_Node* node)
{
	fn_005584ee_Node* next = node;
	if (node != field_08) {
		do {
			fn_005584ee(next->right);
			next = next->left;
			node->value.~fn_00558621_Pair();
			::operator delete(node);
			node = next;
		} while (next != field_08);
	}
}

// HYPOTHESIS: owning class unknown; an in-order iterator over a red-black tree node
struct fn_00558569_Node
{
	fn_00558569_Node* left;
	fn_00558569_Node* parent;
	fn_00558569_Node* right;
	char pad[0x451 - 0x0c];
	char isnil;
};

class fn_00558569_Iterator
{
public:
	fn_00558569_Node* ptr;
	void fn_00558569();
};

// FUNCTION: STARFLEETOP 0x00558569
void fn_00558569_Iterator::fn_00558569()
{
	if (!ptr->right->isnil) {
		fn_00558569_Node* r = ptr->right;
		while (!r->left->isnil)
			r = r->left;
		ptr = r;
	} else {
		fn_00558569_Node* node;
		while (ptr == (node = ptr->parent)->right)
			ptr = node;
		if (ptr->right != node)
			ptr = node;
	}
}

// FUNCTION: STARFLEETOP 0x005585a1
void fn_005585a1(void* where, int32u value)
{
	new (where) nDatabase::tID(value);
}

// FUNCTION: STARFLEETOP 0x00558621
fn_00558621_Pair::~fn_00558621_Pair()
{
}

// HYPOTHESIS: the same container as fn_005580fe_Container; erases the whole range
// FUNCTION: STARFLEETOP 0x005586d9
void fn_005580fe_Container::fn_005586d9()
{
	fn_005580fe_Iterator result;
	fn_005580fe_Iterator first;
	first.ptr = field_04->next;
	fn_005580fe_Iterator last;
	last.ptr = field_04;
	fn_00558136(&result, first, last);
}
