// Unit:      unsorted/fn_0060B000.cpp
// Functions: 0x0060b38c to 0x0060b529, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0060b3f4_Object.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c3a698;
extern int g_00c3a69c;

class fn_0060b3be_owner
{
public:
	void fn_0060b3be();
};

// FUNCTION: STARFLEETOP 0x0060b3be
void fn_0060b3be_owner::fn_0060b3be()
{
	g_00c3a698 = 0;
	g_00c3a69c = 0;
}

// HYPOTHESIS: an unnamed class; only its destructor at 0x0060b464 is used here.
class fn_0060b464_object
{
public:
	~fn_0060b464_object();
};

// HYPOTHESIS: the layout and body of fn_005ef80b_holder (0x005ef80b), those of std::auto_ptr.
class fn_0060b529_holder
{
public:
	fn_0060b529_holder(fn_0060b464_object* p) : m_owns(p != 0), m_ptr(p) {}
	~fn_0060b529_holder() { fn_0060b529(); }
	fn_0060b529_holder& fn_0060b4df(const fn_0060b529_holder& other) throw();
	void fn_0060b529();

	// HYPOTHESIS: std::auto_ptr's release, expanded in the assignment at 0x0060b4df.
	fn_0060b464_object* release() const
	{
		((fn_0060b529_holder*)this)->m_owns = false;
		return m_ptr;
	}

	bool m_owns;
	fn_0060b464_object* m_ptr;
};

// HYPOTHESIS: the factory of the object owned by the auto_ptr at 0x00c3a698, as 0x004bdc4d.
// FUNCTION: STARFLEETOP 0x0060b3f4
fn_0060b3f4_Object* fn_0060b3f4()
{
	if (g_00c3a69c == 0)
		((fn_0060b529_holder*)&g_00c3a698)->fn_0060b4df(
			fn_0060b529_holder((fn_0060b464_object*)new fn_0060b3f4_Object));
	return (fn_0060b3f4_Object*)g_00c3a69c;
}

// Creates the owned object on first use.
// FUNCTION: STARFLEETOP 0x0060b47b
void fn_0060b3f4_Object::fn_0060b47b()
{
	if (field_00 == 0)
		field_00 = new fn_006f23c0_object(1, 1, 0);
}

// FUNCTION: STARFLEETOP 0x0060b4c1
void fn_0060b3f4_Object::fn_0060b4c1()
{
	if (field_00)
	{
		delete field_00;
		field_00 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0060b4df
fn_0060b529_holder& fn_0060b529_holder::fn_0060b4df(const fn_0060b529_holder& other) throw()
{
	if (m_ptr != other.m_ptr)
	{
		if (m_owns)
			delete m_ptr;
		m_owns = other.m_owns;
		m_ptr = other.release();
	}
	else if (other.m_owns)
	{
		m_owns = true;
		other.release();
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0060b529
void fn_0060b529_holder::fn_0060b529()
{
	if (m_owns)
		delete m_ptr;
}
