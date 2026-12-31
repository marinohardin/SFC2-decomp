// Unit:      unsorted/fn_0060B000.cpp
// Functions: 0x0060b38c to 0x0060b529, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0060b3f4_Object.h"


extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c3a698;
extern int g_00c3a69c;

class fn_0060b3be_owner
{
public:
	void fn_0060b3be();
};

// HYPOTHESIS: the atexit registrations of two globals; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();
void fn_0060b3d9();

// HYPOTHESIS: an atexit registration; what it registers is written by the unit of 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060b38c
void fn_0060b38c()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0060b398
void fn_0060b398()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0060b3a4
void fn_0060b3a4()
{
	atexit(fn_004bd431);
}

#include "unsorted/tPanelMgr.h"

// MATCH-ONLY: the element's first slot, called through a view; its class is not known.
class fn_0060b3b0_slots
{
public:
	virtual void vfunction1();
};

// HYPOTHESIS: forwards to the element's first virtual function.
// FUNCTION: STARFLEETOP 0x0060b3b0
void fn_0060b3b0_element::fn_0060b3b0()
{
	((fn_0060b3b0_slots*)this)->vfunction1();
}

// FUNCTION: STARFLEETOP 0x0060b3be
void fn_0060b3be_owner::fn_0060b3be()
{
	g_00c3a698 = 0;
	g_00c3a69c = 0;
}

// HYPOTHESIS: the atexit registration of the global at 0x00c3a698; its destructor wrapper at
// 0x0060b3d9 is not defined in a unit yet.
// FUNCTION: STARFLEETOP 0x0060b3cd
void fn_0060b3cd()
{
	atexit(fn_0060b3d9);
}

// HYPOTHESIS: an unnamed class that owns the object its destructor (0x0060b464) ends and frees.
class fn_0060b464_object
{
public:
	~fn_0060b464_object();

	fn_006f23c0_object* m_00;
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

// FUNCTION: STARFLEETOP 0x0060b45e
fn_0060b3f4_Object::fn_0060b3f4_Object()
	: field_00(0)
{
}

// FUNCTION: STARFLEETOP 0x0060b464
fn_0060b464_object::~fn_0060b464_object()
{
	delete m_00;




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

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060b55b
void fn_0060b55b()
{
	atexit( fn_004bd431 );
}
