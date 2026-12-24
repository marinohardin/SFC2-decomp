//	tSchematicPanel.cpp: tSchematicPanel.
// Evidence:  RTTI and vtable class names (original file unknown)

#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );
void fn_004d37d3( long arg1, long arg2 );
void fn_007364c0( char* aDest, const char* aSource );

#include "unsorted/tSchematicPanel.h"





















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

// FUNCTION: STARFLEETOP 0x004a6069
void tSchematicPanel::fn_004a6069( const char* text )
{
	fn_004d37d3((long) m_psz18, (long) text);
	fn_004d37d3((long) m_psz58, (long) text);
	fn_007364c0(m_1c, text);
}
