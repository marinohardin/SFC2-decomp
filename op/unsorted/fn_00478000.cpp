//	fn_00478000.cpp: functions by 4 KB page, 0x0047835f to 0x00478f66.
// Evidence:  page (original file unknown)

#include <string>

#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tObject_0090b730.h"

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0047835f
void tState_CampaignSelector::vfunction15(c_0046aa10_message *param_1)
{
	switch (param_1->m_04)
	{
	case 0x103:
		param_1->id = 0x102;
		break;
	}
}

}

// HYPOTHESIS: the object at 0x0090e008; other units keep their own view of it in a .cpp.
class fn_00478db4_elem
{
public:
	void fn_005d46d3();
};

extern fn_00478db4_elem *g_0090e008;

// HYPOTHESIS: the owning class is not identified; members are named by offset, and the text at
// +0x144 is a std::string (assigned through std::string::assign at 0x0040428e).
class fn_00478db4_owner
{
public:
	void fn_00478db4();
	std::string fn_00478def(const std::string &arg);
	std::string fn_00478e2a(const std::string &arg);

	char pad_000[0x13c];
	long m_13c;
	char pad_140[0x144 - 0x140];
	std::string m_144;
	char pad_154[0x17c - 0x154];
	bool m_17c;
};

// FUNCTION: STARFLEETOP 0x00478db4
void fn_00478db4_owner::fn_00478db4()
{
	m_13c = 0;
	m_17c = false;
	if (g_0090e008 != 0)
	{
		m_13c = 4;
		g_0090e008->fn_005d46d3();
	}
	gObject_0090b730.fn_0060ca42(0);
}

// FUNCTION: STARFLEETOP 0x00478def
std::string fn_00478db4_owner::fn_00478def(const std::string &arg)
{
	m_144 = "";
	return fn_00478e2a(arg);
}
