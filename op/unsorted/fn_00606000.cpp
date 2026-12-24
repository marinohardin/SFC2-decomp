// Unit:      unsorted/fn_00606000.cpp
// Functions: 0x0060603f to 0x0060623a, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a pointer at +0 and a tOptex at +4, as the class of 0x005ea887; neither it nor the
// pointee is named. The pointee's cleanup is fn_006060eb (ecx only), so it is called by that name.
void __fastcall fn_006060eb(void* object);

struct fn_006060ba_owner
{
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x006060ba
void __fastcall fn_006060ba(fn_006060ba_owner* owner)
{
	owner->m_04.Enter();
	void* object = owner->m_00;
	if (object != NULL) {
		fn_006060eb(object);
		::operator delete(object);
		owner->m_00 = NULL;
	}
	owner->m_04.Leave();
}

// HYPOTHESIS: a tree destructor, as 0x005fb0e4, of a tree whose types are not known; its range
// erase (0x00606157) is not written, so the tree stands alone here with only what this touches.
struct fn_0060611f_node
{
	fn_0060611f_node* m_left;
};

struct fn_0060611f_iterator
{
	fn_0060611f_iterator() {}
	fn_0060611f_iterator(fn_0060611f_node* p) : m_ptr(p) {}
	fn_0060611f_node* m_ptr;
};

class fn_0060611f_tree
{
public:
	~fn_0060611f_tree();
	fn_0060611f_iterator fn_00606157(fn_0060611f_iterator first, fn_0060611f_iterator last);
	fn_0060611f_iterator begin() { return fn_0060611f_iterator(m_head->m_left); }
	fn_0060611f_iterator end() { return fn_0060611f_iterator(m_head); }

	char m_00[4];
	fn_0060611f_node* m_head;
	fn_0060611f_node* m_nil;
	char m_0c[4];
	int m_size;
};

// FUNCTION: STARFLEETOP 0x0060611f
fn_0060611f_tree::~fn_0060611f_tree()
{
	fn_00606157(begin(), end());
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}
