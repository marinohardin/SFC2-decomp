// Unit:      unsorted/fn_0052BE16.cpp
// Functions: 0x0052be16 to 0x0052bf92, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/fn_0052e3a5_owner.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0096ed60.h"

class tObject_0090be60;
extern tObject_0090be60 *gObject_0090be60;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the class is not known; only the two strings its destructor destroys, at +0x04 and
// +0x18, are declared.
class fn_0052be16_owner
{
public:
	~fn_0052be16_owner();

	long		field_00;
	std::string	field_04;
	long		field_14;
	std::string	field_18;
};

// FUNCTION: STARFLEETOP 0x0052be16
fn_0052be16_owner::~fn_0052be16_owner()
{
}

// FUNCTION: STARFLEETOP 0x0052bf32
void tObject_0096ed60::fn_0052bf32()
{
	m_a8 = false;
	m_44 = false;
	if (m_48) {
		g_008e1060.fn_00423831();
		if (gObject_0090be60) {
			reinterpret_cast<fn_00426e9b_Class *>(gObject_0090be60)->fn_00426ee2();
		}
		m_48->fn_0052e3a5();
		delete m_48;
		m_48 = 0;
		m_34.clear();
	}
}
