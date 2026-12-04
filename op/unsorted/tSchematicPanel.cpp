//	tSchematicPanel.cpp: tSchematicPanel.
// Evidence:  RTTI and vtable class names (original file unknown)

#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: only the members vfunction5 and vfunction6 use are declared, and the other
// virtuals and any base class are left out; the member names are their offsets.
class tSchematicPanel
{
public:
	virtual void vfunction5();
	virtual void vfunction6();

	char m_pad04[0x8];
	long m_0c;
	char m_pad10[0x8];
	// HYPOTHESIS: control names, as fn_004d3340 takes one.
	const char* m_psz18;
	char m_pad1c[0x3c];
	const char* m_psz58;
	char m_pad5c[0xb9];
	// HYPOTHESIS: a flag; only the byte store in vfunction6 shows it.
	char m_115;
};

// FUNCTION: STARFLEETOP 0x004a6015
void tSchematicPanel::vfunction5()
{
	if (m_0c == 1)
		fn_004d3340(m_psz18);
	else
		fn_004d3340(m_psz58);
}

// FUNCTION: STARFLEETOP 0x004a602a
void tSchematicPanel::vfunction6()
{
	fn_004d3306((long) m_psz18);
	fn_004d3306((long) m_psz58);
	m_115 = 0;
}
