// Unit:      unsorted/fn_00524CEC.cpp
// Functions: 0x00524cec to 0x00524fc5, 10 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00524f48_List.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00524cc9
void fn_00524cc9()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00524cda
tMatrix g_0096eb40;






















#include <string.h>
#include "unsorted/fn_00524daa_Class.h"
#include "unsorted/fn_00525b71_elem.h"
// MATCH-ONLY: the library member claimed at 0x00525b71, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_00525b71_owner { std::list<fn_00525b71_elem>::iterator fn_00525b71( std::list<fn_00525b71_elem>::iterator _P, const fn_00525b71_elem& _X ); };
#include "unsorted/fn_00525085_owner.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tObject_004274f4.h"

// FUNCTION: STARFLEETOP 0x00524cec
fn_00524daa_Class::fn_00524daa_Class()
{
	m24 = -1;
	m30 = -1;
	m40 = 1;
	m4c = 1;
	m28 = 2;
	m2c = 0;
	m44 = 15;
	m46 = 25;
	m48 = false;
	m50 = 0;
	m52 = false;
	m60 = 0;
}

// FUNCTION: STARFLEETOP 0x00524dfa
short fn_00524daa_Class::fn_00524dfa(int aID)
{
	if (m24 == -1)
		m24 = aID;
	if (((fn_00524f48_List *)this)->fn_00524f92(aID))
		return ((fn_00524f48_List *)this)->fn_00524f48(aID);
	tAICaptain *captain = reinterpret_cast<tAICaptain *>(g_p0090bed4->fn_005235a7(aID));
	if (captain) {
		captain->fn_0051f184((tObject_00525081 *)this);
		fn_00525b71_elem entry;
		memset(&entry, 0, sizeof(entry));
		entry.field_00 = aID;
		entry.field_04 = 0;
		entry.field_08 = 0;
		entry.field_0c = m4c;
		entry.field_14 = -1;
		entry.field_18 = false;
		entry.field_19 = false;
		((fn_00525b71_owner *)&m00)->fn_00525b71(((std::list<fn_00525b71_elem> *)&m00)->end(), entry);
		((tObject_004274f4 *)this)->fn_0052524a(aID, 1);
		((fn_00525085_owner *)this)->fn_00525085(aID, 1, true);
		((tObject_004274f4 *)this)->fn_005250f1(aID, m40);
		return m00.m08 - 1;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00524ead
bool fn_00524daa_Class::fn_00524ead(int aID)
{
	fn_00524f48_List *ships = (fn_00524f48_List *)this;
	bool wasLeader = m24 == aID;
	ships->fn_00524fc5(aID);
	for (fn_00524f48_Node *node = ships->m_head->m_next; node != ships->m_head; node = node->m_next) {
		if (node->m_value == aID) {
			node->m_prev->m_next = node->m_next;
			node->m_next->m_prev = node->m_prev;
			delete node;
			m00.m08--;
			if (wasLeader) {
				m24 = -1;
				for (fn_00524f48_Node *next = ships->m_head->m_next; next != ships->m_head; next = next->m_next) {
					if (((tObject_00525081 *)this)->fn_00525228(next->m_value)) {
						fn_00525001(next->m_value, 1);
						break;
					}
				}
			}
			tAICaptain *captain = reinterpret_cast<tAICaptain *>(g_p0090bed4->fn_005235a7(aID));
			if (captain)
				captain->fn_0051f184(0);
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00524f48
short fn_00524f48_List::fn_00524f48(int value)
{
	short index = 0;
	for (fn_00524f48_Node* node = m_head->m_next; node != m_head; node = node->m_next) {
		if (node->m_value == value)
			return index;
		index++;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00524f6a
short fn_00524f48_List::fn_00524f6a(int value)
{
	short index = 0;
	for (fn_00524f48_Node* node = m_head->m_next; node != m_head; node = node->m_next) {
		if (node->m_value == value)
			return index;
		if ((node->m_flags & 2) > 0)
			index++;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00524f92
bool fn_00524f48_List::fn_00524f92(int value)
{
	return fn_00524f48(value) != -1;
}

// FUNCTION: STARFLEETOP 0x00524fa9
short fn_00524f48_Node::fn_00524fa9()
{
	return (short)m_value;
}

// FUNCTION: STARFLEETOP 0x00524fae
int fn_00524f48_List::fn_00524fae()
{
	int count = 0;
	for (fn_00524f48_Node* node = m_head->m_next; node != m_head; node = node->m_next) {
		if ((node->m_flags & 2) > 0)
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00524fc5
bool fn_00524f48_List::fn_00524fc5(int value)
{
	fn_00524f48_Node* node = m_list->m_next;
	while (node != m_list) {
		if (node->m_value == value) {
			node->m_prev->m_next = node->m_next;
			node->m_next->m_prev = node->m_prev;
			delete node;
			m_count--;
			return true;
		}
		node = node->m_next;
	}
	return false;
}
