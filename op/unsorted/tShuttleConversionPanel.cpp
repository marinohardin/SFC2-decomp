//	tShuttleConversionPanel.cpp: the shuttle conversion panel.
// Evidence:  the symbol table's class (RTTI); original file unknown

#include "unsorted/tArea3Panel.h"

#include "unsorted/tShuttleConversionPanel.h"
// The class is in unsorted/tShuttleConversionPanel.h; empty lines keep the line numbers.
#include "unsorted/tSeqScene.h"
#include "unsorted/tGenericRect.h"
tGenericRect *fn_0048dee8( int index, tObjBase *parent );
extern tObjBase *g_00916f78;
extern tObjBase *g_00916f7c;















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

// FUNCTION: STARFLEETOP 0x0048df8a
// FUNCTION: STARFLEETOP 0x0048dfa6
tShuttleConversionPanel::~tShuttleConversionPanel()
{
	if (m_18)
	{
		m_18->field_F8 = 0;
		delete m_18;
		m_18 = 0;
	}
	if (m_1c)
	{
		m_1c->field_F8 = 0;
		delete m_1c;
		m_1c = 0;
	}
	if (m_20)
	{
		m_20->field_F8 = 0;
		delete m_20;
		m_20 = 0;
	}
	if (m_24)
	{
		m_24->field_F8 = 0;
		delete m_24;
		m_24 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0048e20c
void tShuttleConversionPanel::fn_0048e20c()
{
	if (!m_60)
	{
		int row = 0;
		// MATCH-ONLY: the count is kept apart from the row; an index loop compares the row with 4.
		for (int n = 4; n != 0; n--)
		{
			tGenericRect *rect = fn_0048dee8(row, g_00916f78);
			if (rect)
			{
				m_40[row] = rect->field_34.top;
				m_48[row] = rect->field_34.left - 2;
			}
			row++;
		}
		bool swapped;
		do
		{
			swapped = false;
			for (int j = 0; j < 3; j++)
			{
				if (m_40[j + 1] < m_40[j])
				{
					unsigned short t = m_40[j];
					m_40[j] = m_40[j + 1];
					m_40[j + 1] = t;
					t = m_48[j];
					m_48[j] = m_48[j + 1];
					m_48[j + 1] = t;
					swapped = true;
				}
			}
		} while (swapped);
	}
	else
	{
		int row = 0;
		for (int n = 4; n != 0; n--)
		{
			tGenericRect *rect = fn_0048dee8(row, g_00916f7c);
			if (rect)
			{
				m_50[row] = rect->field_34.top;
				m_58[row] = rect->field_34.left;
			}
			row++;
		}
		bool swapped;
		do
		{
			swapped = false;
			for (int j = 0; j < 3; j++)
			{
				// The original compares the other set of rows here.
				if (m_40[j + 1] < m_40[j])
				{
					unsigned short t = m_50[j];
					m_50[j] = m_50[j + 1];
					m_50[j + 1] = t;
					t = m_58[j];
					m_58[j] = m_58[j + 1];
					m_58[j + 1] = t;
					swapped = true;
				}
			}
		} while (swapped);
	}
}
