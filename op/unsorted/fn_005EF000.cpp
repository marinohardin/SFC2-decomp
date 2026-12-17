// Unit:      unsorted/fn_005EF000.cpp
// Functions: 0x005ef01b to 0x005efb0d, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: an unnamed class; only its destructor at 0x005edda5 is used here.
class fn_005edda5_object
{
public:
	~fn_005edda5_object();
};

// HYPOTHESIS: the layout and body are those of std::auto_ptr, so this may be its destructor.
class fn_005ef80b_holder
{
public:
	void fn_005ef80b();

	bool m_owns;
	fn_005edda5_object* m_ptr;
};

// HYPOTHESIS: an unnamed class with seven strings followed by seven flags.
class fn_005ef938_object
{
public:
	void fn_005ef938(std::string& name, int index);
	void fn_005ef958(bool& flag, int index);
	bool fn_005efa59();

	int m_0;
	std::string m_names[7];
	bool m_flags[7];
};

// FUNCTION: STARFLEETOP 0x005ef80b
void fn_005ef80b_holder::fn_005ef80b()
{
	if (m_owns)
		delete m_ptr;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef891
void fn_005ef891()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef89d
void fn_005ef89d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef8a9
void fn_005ef8a9()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005ef938
void fn_005ef938_object::fn_005ef938(std::string& name, int index)
{
	name = m_names[index];
}

// FUNCTION: STARFLEETOP 0x005ef958
void fn_005ef938_object::fn_005ef958(bool& flag, int index)
{
	flag = m_flags[index];
}

// FUNCTION: STARFLEETOP 0x005efa59
bool fn_005ef938_object::fn_005efa59()
{
	for (int i = 0; i < 7; i++)
	{
		if (m_flags[i])
			return true;
	}
	return false;
}
