// Unit:      unsorted/fn_0052BE16.cpp
// Functions: 0x0052be16 to 0x0052bf92, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/fn_0052e3a5_owner.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0096ed60.h"

class tObject_0090be60;
extern tObject_0090be60 *gObject_0090be60;
extern tEntityMgr g_008e1060;
extern fn_0058b434_owner* g_0096f0d4;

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

// HYPOTHESIS: the class is not known; only the string it destroys, at +0x40, is declared.
class fn_0052be50_owner
{
public:
	void fn_0052be50();

	char		field_00[0x40];
	tString		field_40;
};

// FUNCTION: STARFLEETOP 0x0052be50
void fn_0052be50_owner::fn_0052be50()
{
	field_40.tString::~tString();
}

// HYPOTHESIS: loads the ship list, once; the second file name, left empty, is the fighters'
// (0x0058d7fa passes both).
// FUNCTION: STARFLEETOP 0x0052be58
void tObject_0096ed60::fn_0052be58()
{
	m_a8 = false;
	m_34.fn_0052dbc7();
	if (!g_0096f0d4) {
		g_0096f0d4 = new fn_0058b434_owner;
		m_32c = true;
		std::string shipSpecs("Assets/Specs/ShipList.txt");
		std::string fighterSpecs;
		g_0096f0d4->fn_0058b957(shipSpecs, fighterSpecs);
	}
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

// FUNCTION: STARFLEETOP 0x0052bf92
bool tObject_0096ed60::fn_0052bf92(const char *aName)
{
	fn_0052bf32();
	for (int i = 0; i < 20; i++) {
		m_bd[i] = false;
		m_a9[i] = false;
		m_d1[i] = false;
		m_e8[i] = -1;
		m_138[i] = 0;
	}
	m_48 = new fn_0052e3a5_owner((int)this);
	if (m_48->fn_0052e41e(aName) == 0) {
		return true;
	}
	delete m_48;
	m_48 = 0;
	return false;
}
