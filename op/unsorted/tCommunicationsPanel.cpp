//	tCommunicationsPanel.cpp: tCommunicationsPanel, a tArea3Panel.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: only the overrides matched code uses are declared.
class tCommunicationsPanel : public tArea3Panel
{
public:
	virtual ~tCommunicationsPanel();
	virtual void vfunction2();
};

// FUNCTION: STARFLEETOP 0x0048ac48
void tCommunicationsPanel::vfunction2()
{
	fn_004d3331(m_psz04);
	fn_004d3331("CommButtons");
}

// FUNCTION: STARFLEETOP 0x0048ac5e
// FUNCTION: STARFLEETOP 0x0048ac7a
tCommunicationsPanel::~tCommunicationsPanel()
{
	fn_004d3340("CommButtons");
}
