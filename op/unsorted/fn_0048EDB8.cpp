//	fn_0048EDB8.cpp: the shuttle conversion panel's show and hide members.
// Evidence:  page (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tShuttleConversionPanel.h"

extern bool g_b0090e004;

// HYPOTHESIS: a member of the panel; it lies before its slot 1 and hands the same name to
// fn_004d3340.
// FUNCTION: STARFLEETOP 0x0048edb8
void tShuttleConversionPanel::fn_0048edb8()
{
	fn_004d3340( m_psz04 );
}

// FUNCTION: STARFLEETOP 0x0048edc2
void tShuttleConversionPanel::vfunction2()
{
	if (!g_b0090e004)
	{
		if (!m_60)
			m_psz04 = "A3_ShuttleConversion";
		else
			m_psz04 = "A3_FIGHTERS";
		fn_004d3331( m_psz04 );
		fn_0048edf6();
	}
}
