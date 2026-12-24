// Unit:      unsorted/fn_00606000.cpp
// Functions: 0x0060603f to 0x0060623a, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/tObject_00479331.h"

// HYPOTHESIS: a map's operator[] for two 4-byte types, as 0x0060a88f; the owner is not known.
class fn_0060603f_object
{
public:
	int* fn_0060603f(const unsigned long& key);
};

// FUNCTION: STARFLEETOP 0x0060603f
int* fn_0060603f_object::fn_0060603f(const unsigned long& key)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(fn_00479331_value(*(const long*)&key, long()));
	return (int*)&(*r.first).second;
}

// HYPOTHESIS: the result of the tree insert, as std::map::insert returns it.
struct fn_00606068_result
{
	fn_00606068_result(const fn_00479331_iterator& a, const bool& b) : first(a), second(b) {}
	fn_00479331_iterator first;
	bool second;
};

// HYPOTHESIS: a map's insert for two 4-byte types, as 0x0060a9f6; the owner is not known.
class fn_00606068_object
{
public:
	fn_00606068_result fn_00606068(const fn_00479331_value& value);
};

// FUNCTION: STARFLEETOP 0x00606068
fn_00606068_result fn_00606068_object::fn_00606068(const fn_00479331_value& value)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(value);
	return fn_00606068_result(r.first, r.second);
}

// HYPOTHESIS: a pointer at +0 and a tOptex at +4, as the class of 0x005ea887; neither it nor the
// pointee is named. The pointee's cleanup is fn_006060eb (ecx only), so it is called by that name.
void __fastcall fn_006060eb(void* object);

struct fn_006060ba_owner
{
	~fn_006060ba_owner();

	void* m_00;
	tOptex m_04;
};

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
inline tOptex::~tOptex() throw()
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

void __fastcall fn_006060ba(fn_006060ba_owner* owner);

// HYPOTHESIS: the destructor of the class 0x006060ba empties.
// FUNCTION: STARFLEETOP 0x0060608b
fn_006060ba_owner::~fn_006060ba_owner()
{
	fn_006060ba(this);
}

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

// HYPOTHESIS: a tree destructor, as 0x005fb0e4, of a tree whose types are not known, so the tree
// stands alone here with only what it and its range erase (0x00606157) touch.
struct fn_0060611f_node
{
	fn_0060611f_node* m_left;
	fn_0060611f_node* m_parent;
	fn_0060611f_node* m_right;
};

struct fn_0060611f_iterator
{
	fn_0060611f_iterator() {}
	fn_0060611f_iterator(fn_0060611f_node* p) : m_ptr(p) {}
	void fn_0052e144();
	fn_0060611f_iterator operator++(int) { fn_0060611f_iterator tmp = *this; fn_0052e144(); return tmp; }
	bool operator!=(const fn_0060611f_iterator& other) const { return m_ptr != other.m_ptr; }
	fn_0060611f_node* m_ptr;
};

class fn_0060611f_tree
{
public:
	~fn_0060611f_tree();
	fn_0060611f_iterator fn_00606157(fn_0060611f_iterator first, fn_0060611f_iterator last);
	fn_0060611f_iterator fn_0060ac82(fn_0060611f_iterator where);
	void fn_006061df(fn_0060611f_node* root);
	fn_0060611f_iterator begin() { return fn_0060611f_iterator(m_head->m_left); }
	fn_0060611f_iterator end() { return fn_0060611f_iterator(m_head); }

	char m_00[4];
	fn_0060611f_node* m_head;
	fn_0060611f_node* m_nil;
	char m_0c[4];
	int m_size;
};

// HYPOTHESIS: the destructor of the pointee that 0x006060ba deletes: its own cleanup (0x006061cb),
// then the tree at +0. 0x006060ba calls it by the name declared above.
class fn_006060eb_object
{
public:
	~fn_006060eb_object();
	void fn_006061cb();

	fn_0060611f_tree m_00;
};

// FUNCTION: STARFLEETOP 0x006060eb
fn_006060eb_object::~fn_006060eb_object()
{
	fn_006061cb();
}

// FUNCTION: STARFLEETOP 0x0060611f
fn_0060611f_tree::~fn_0060611f_tree()
{
	fn_00606157(begin(), end());
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: the library's tree range erase for the same tree; 0x006061df erases a subtree and
// 0x0060ac82 one element.
// FUNCTION: STARFLEETOP 0x00606157
fn_0060611f_iterator fn_0060611f_tree::fn_00606157(fn_0060611f_iterator first, fn_0060611f_iterator last)
{
	if (m_size == 0 || first != begin() || last != end())
	{
		while (first != last)
			fn_0060ac82(first++);
		return first;
	}
	fn_006061df(m_head->m_parent);
	m_head->m_parent = m_nil, m_size = 0;
	m_head->m_left = m_head, m_head->m_right = m_head;
	return begin();
}

// FUNCTION: STARFLEETOP 0x006061df
void fn_0060611f_tree::fn_006061df(fn_0060611f_node* root)
{
	for (fn_0060611f_node* y = root; root != m_nil; root = y)
	{
		fn_006061df(y->m_right);
		y = y->m_left;
		::operator delete(root);
	}
}

#include "unsorted/tAccessPointer_0060422e.h"

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_0060620f
{
public:
	tOptex	field_00;
	~tAccessPointer_0060620f();
};

// MATCH-ONLY: the cast names the folded Done by its one symbol.
// FUNCTION: STARFLEETOP 0x0060620f
tAccessPointer_0060620f::~tAccessPointer_0060620f()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

#include "Common/MemberCallback.h"

class tPanelMgr;

// MATCH-ONLY: the destructor is empty and inlines into the deleting destructor, which calls
// ~tCallback<long> directly.
// FUNCTION: STARFLEETOP 0x0060623a
template<>
inline tMemberCallback<tPanelMgr,long>::~tMemberCallback()
{}

// MATCH-ONLY: nothing claimed here constructs one, so an explicit instantiation emits the vtable
// and the deleting destructor.
template class tMemberCallback<tPanelMgr,long>;
