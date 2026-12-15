//	tShuttleConversionPanel.cpp: the shuttle conversion panel.
// Evidence:  the symbol table's class (RTTI); original file unknown

#include "unsorted/tArea3Panel.h"

#include "unsorted/tShuttleConversionPanel.h"
// The class is in unsorted/tShuttleConversionPanel.h; empty lines keep the line numbers.



















// FUNCTION: STARFLEETOP 0x0048df23
tShuttleConversionPanel::tShuttleConversionPanel()
{
	m_18 = 0;
	m_1c = 0;
	m_20 = 0;
	m_24 = 0;
	m_28 = false;
	m_60 = false;
	m_08 = 11;
	vfunction2();
	fn_0048e20c();
	for (int i = 0; i < 4; i++)
		m_2c[i] = 0;
	m_10 = 0.0;
}
