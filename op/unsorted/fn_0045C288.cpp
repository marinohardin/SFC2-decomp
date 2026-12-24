// Unit:      unsorted/fn_0045C288.cpp
// Functions: 0x0045c288 to 0x0045cf8a, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a byte-sized flag; only the read is known.
extern char g_0090bf20;

// FUNCTION: STARFLEETOP 0x0045c701
char fn_0045c701()
{
	return g_0090bf20;
}

// HYPOTHESIS: a list; the head node's first word is the first element and erase() takes a range.
class fn_0045cbfa_list
{
public:
	struct node
	{
		node*	next;
	};

	struct iterator
	{
		// HYPOTHESIS: a declared constructor, so the value returns through a hidden pointer.
		iterator(node* q) : p(q) {}

		node*	p;
	};

	iterator fn_0045cb86(iterator first, iterator last);
	void fn_0045cbfa();

	char	pad00[0x4];
	node*	m_4;
};

// HYPOTHESIS: an assignment operator; the word at +0 is not copied.
class fn_0045cf63_owner
{
public:
	fn_0045cf63_owner& fn_0045cf63(const fn_0045cf63_owner& other);

	long	m_0;
	long	m_4;
	char	m_8;
	long	m_c;
	long	m_10;
	long	m_14;
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0045cb75_owner
{
public:
	int fn_0045cb75(int a1);
	int fn_0045cca4(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

#include "unsorted/tObject_00479331.h"

// HYPOTHESIS: a map<long,long>::operator[], as 0x00479331; the owner is not known.
class fn_0045cade_object
{
public:
	int *fn_0045cade(char *key);
};

// FUNCTION: STARFLEETOP 0x0045cade
int *fn_0045cade_object::fn_0045cade(char *key)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(fn_00479331_value(*(const long*)key, long()));
	return (int*)&(*r.first).second;
}

// FUNCTION: STARFLEETOP 0x0045cb75
int fn_0045cb75_owner::fn_0045cb75(int a1)
{
	return fn_0045cca4(m_8, 1, a1);
}

// FUNCTION: STARFLEETOP 0x0045cbfa
void fn_0045cbfa_list::fn_0045cbfa()
{
	fn_0045cb86(iterator(m_4->next), iterator(m_4));
}

#include <new>

// HYPOTHESIS: the element type is not recovered; only its copy constructor (0x004598d4) is called.
struct fn_0045cf36_elem
{
	fn_0045cf36_elem(const fn_0045cf36_elem&);
};

// HYPOTHESIS: the library's _Construct for that element.
// FUNCTION: STARFLEETOP 0x0045cf36
void fn_0045cf36(fn_0045cf36_elem* _P, const fn_0045cf36_elem& _V)
{
	new ((void*)_P) fn_0045cf36_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0045cf63
fn_0045cf63_owner& fn_0045cf63_owner::fn_0045cf63(const fn_0045cf63_owner& other)
{
	m_4 = other.m_4;
	m_8 = other.m_8;
	m_c = other.m_c;
	m_10 = other.m_10;
	m_14 = other.m_14;
	return *this;
}
