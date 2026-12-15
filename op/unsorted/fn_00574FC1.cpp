// Unit:      unsorted/fn_00574FC1.cpp
// Functions: 0x00574fc1 to 0x00574fdf, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Switch/DataHandler.h"

// HYPOTHESIS: the object is a tDataHandler, perhaps indirectly: 0x00574fc1 calls the virtual at +0x1c on
// its own object and releases the result through a tRefCount at +0xc, as tDataHandler's slot 7
// returns it.
class fn_00574fc1_owner : public nSwitch::tDataHandler
{
public:
	void fn_00574fc1();
};

// FUNCTION: STARFLEETOP 0x00574fc1
void fn_00574fc1_owner::fn_00574fc1()
{
	fn_slot7();
}

// HYPOTHESIS: the 0x4c-byte object built by fn_00574fdf is unnamed; its constructor takes the value at +0xd0 and the owner.
class fn_00574fdf_object
{
public:
	fn_00574fdf_object(void* arg, class fn_00574fdf_owner* owner);
	char m_pad[0x4c];
};

class fn_00574fdf_owner
{
public:
	void fn_00574fdf(fn_00574fdf_object** out);

	char	pad00[0xd0];
	void	*m_d0;
};

// FUNCTION: STARFLEETOP 0x00574fdf
void fn_00574fdf_owner::fn_00574fdf(fn_00574fdf_object** out)
{
	*out = new fn_00574fdf_object(m_d0, this);
}
