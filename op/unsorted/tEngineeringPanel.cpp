//	tEngineeringPanel.cpp: tEngineeringPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: layout recovered from the destructor (0x0048b730) only; unknown members are
// named by offset.
class tEngineeringPanel : public tArea3Panel
{
public:
	virtual ~tEngineeringPanel();

	char m_pad08[8];
	char m_sz10[0x40];	// HYPOTHESIS: names the destructor passes to 0x004d3306
	char m_sz50[0x40];
	int m_n90;
};

// FUNCTION: STARFLEETOP 0x0048b714
// FUNCTION: STARFLEETOP 0x0048b730
tEngineeringPanel::~tEngineeringPanel()
{
	fn_004d3306( (long) m_sz10 );
	fn_004d3306( (long) m_sz50 );
	m_n90 = 0;
	fn_004d3306( (long) "A3_RepairQueue" );
}
