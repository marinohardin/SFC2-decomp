// Unit:      unsorted/fn_00619000.cpp
// Functions: 0x00619010 to 0x00619bc0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <exception>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00619190_owner
{
public:
	int * fn_00619190();

	char	pad00[0x70];
	int	m_70;
};

// FUNCTION: STARFLEETOP 0x00619190
int * fn_00619190_owner::fn_00619190()
{
	return &m_70;
}

// HYPOTHESIS: a std::exception class with vtable 0x007b6640 and no name in the exe.
class fn_00619af0_owner : public exception
{
public:
	virtual ~fn_00619af0_owner();
};

// FUNCTION: STARFLEETOP 0x00619af0
fn_00619af0_owner::~fn_00619af0_owner()
{
}
