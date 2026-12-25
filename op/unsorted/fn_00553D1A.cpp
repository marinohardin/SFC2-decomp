// Unit:      unsorted/fn_00553D1A.cpp
// Functions: 0x00553d1a to 0x00553d1a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: neither the owner nor the element is known; the bytes give a vector at 0x10 whose
// elements are 0xf8 bytes.
struct fn_00553d1a_elem
{
	char pad00[0xf8];
};

class fn_00553d1a_owner
{
public:
	fn_00553d1a_elem* fn_00553d1a();

	char pad00[0x10];
	std::vector< fn_00553d1a_elem > m_10;
};

// FUNCTION: STARFLEETOP 0x00553d1a
fn_00553d1a_elem* fn_00553d1a_owner::fn_00553d1a()
{
	if( m_10.size() == 0 )
	{
		return 0;
	}
	return m_10.begin();
}
