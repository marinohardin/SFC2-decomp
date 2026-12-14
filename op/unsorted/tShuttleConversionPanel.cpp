//	tShuttleConversionPanel.cpp: the shuttle conversion panel.
// Evidence:  the symbol table's class (RTTI); original file unknown

#include "unsorted/tArea3Panel.h"

class tShuttleConversionPanel : public tArea3Panel
{
public:
	tShuttleConversionPanel();
	virtual void vfunction2();
	virtual void vfunction4();
	void fn_0048e20c();

	// HYPOTHESIS: member types; only the offsets and widths are shown by the constructor.
	int m_08;
	double m_10;
	int m_18;
	int m_1c;
	int m_20;
	int m_24;
	bool m_28;
	int m_2c[4];
	char m_3c[0x24];
	bool m_60;
};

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
