//	tSecurityPanel.cpp: tSecurityPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: a flag choosing which of the two names the panel releases.
extern bool g_00916f5c;

// HYPOTHESIS: layout recovered from the destructor (0x0048d19f) only; unknown members are
// named by offset.
class tSecurityPanel : public tArea3Panel
{
public:
	virtual ~tSecurityPanel();
	// HYPOTHESIS: the exe's vtable (0x007a0098) holds 0x0048d207 in slot 5; slots 3 and 4 are
	// not declared on tArea3Panel yet, so its index here is not the original's.
	virtual void fn_0048d207();

	char m_pad08[8];
	char m_sz10[0x40];	// HYPOTHESIS: names the destructor passes to 0x004d3306
	char m_sz50[0x40];
};

// FUNCTION: STARFLEETOP 0x0048d183
// FUNCTION: STARFLEETOP 0x0048d19f
tSecurityPanel::~tSecurityPanel()
{
	fn_0048d207();
	fn_004d3306( (long) m_sz10 );
	fn_004d3306( (long) m_sz50 );
	fn_004d3306( (long) "A3_CapMarines" );
	fn_004d3306( (long) "A3_HitNRunQueue" );
}

// FUNCTION: STARFLEETOP 0x0048d207
void tSecurityPanel::fn_0048d207()
{
	fn_004d3340( m_psz04 );
	if( g_00916f5c )
		fn_004d3340( "A3_CapMarines" );
	else
		fn_004d3340( "A3_HitNRunQueue" );
}
