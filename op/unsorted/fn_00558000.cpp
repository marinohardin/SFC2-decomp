#include <new>
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

#include "unsorted/fn_0055809f_Record.h"

#include <stdlib.h>
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00558093
void fn_00558093() { atexit( fn_004bd431 ); }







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

#include "unsorted/fn_005580fe_Container.h"
// The container, its node and its iterator are declared there; empty lines keep the line numbers.






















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
// The node's value, a (tID, tShip) pair, is in unsorted/fn_00558621_Pair.h; empty lines keep the line numbers.
#include "unsorted/fn_00558621_Pair.h"






typedef fn_00558621_Pair fn_005584ee_Value;

struct fn_005584ee_Node
{
	fn_005584ee_Node* left;
	fn_005584ee_Node* up;
	fn_005584ee_Node* right;
	fn_005584ee_Value value;
};

// The tree and the iterator are in unsorted/fn_005584ee_Tree.h; empty lines keep the line numbers.
#include "unsorted/fn_005584ee_Tree.h"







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

// fn_00558569_Node and fn_00558569_Iterator are in unsorted/fn_005584ee_Tree.h; empty lines keep the line numbers.
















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
{	// HYPOTHESIS: the library's _Construct; value is the address of the pair to copy
	new (where) fn_00558621_Pair(*(const fn_00558621_Pair*)value);
}

// The pair's implicit destructor, which 0x005584ee calls.
// FUNCTION: STARFLEETOP 0x00558621 ??1fn_00558621_Pair@@QAE@XZ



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
