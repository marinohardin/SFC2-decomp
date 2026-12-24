// Unit:      unsorted/fn_00524CEC.cpp
// Functions: 0x00524cec to 0x00524fc5, 10 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00524f48_List.h"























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
