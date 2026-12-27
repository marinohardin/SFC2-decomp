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
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tShuttleConversionEntry.h"
#include "unsorted/tShuttleConversionEntry_source.h"
extern tEntityMgr g_008e1060;
#include "unsorted/fn_0090be9c_type.h"
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;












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

// FUNCTION: STARFLEETOP 0x0048e05c
void tShuttleConversionPanel::vfunction3(int *param_1)
{
	switch (*param_1)
	{
	case 0x10089:
		fn_0048edb8();
		m_60 = true;
		vfunction2();
		fn_0048e20c();
		break;
	case 0x1008a:
		fn_0048edb8();
		m_60 = false;
		vfunction2();
		fn_0048e20c();
		break;
	case 0x1008e:
		if (!m_24 && !m_28)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
			tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 4);
			if (conversion)
			{
				if (conversion->vfunction3() && conversion->vfunction4())
					((tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89())->vfunction137((int)conversion);
				else
					delete conversion;
			}
			m_28 = true;
		}
		break;
	case 0x1008c:
		if (!m_20 && !m_28)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
			tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 3);
			if (conversion)
			{
				if (conversion->vfunction3() && conversion->vfunction4())
					((tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89())->vfunction137((int)conversion);
				else
					delete conversion;
			}
			m_28 = true;
		}
		break;
	case 0x1008d:
		if (!m_1c && !m_28)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
			tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 2);
			if (conversion)
			{
				if (conversion->vfunction3() && conversion->vfunction4())
					((tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89())->vfunction137((int)conversion);
				else
					delete conversion;
			}
			m_28 = true;
		}
		break;
	case 0x1008b:
		if (!m_18 && !m_28)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
			tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 1);
			if (conversion)
			{
				if (conversion->vfunction3() && conversion->vfunction4())
					((tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89())->vfunction137((int)conversion);
				else
					delete conversion;
			}
			m_28 = true;
		}
		break;
	case 0x1008f:
		if (m_18)
			fn_0048e1fa((tShuttleConversionEntry *)m_18);
		break;
	case 0x10090:
		if (m_20)
			fn_0048e1fa((tShuttleConversionEntry *)m_20);
		break;
	case 0x10091:
		if (m_1c)
			fn_0048e1fa((tShuttleConversionEntry *)m_1c);
		break;
	case 0x10092:
		if (m_24)
			fn_0048e1fa((tShuttleConversionEntry *)m_24);
		break;
	}
}

// HYPOTHESIS: the class is declared in unsorted/tShuttleConversionEntry.cpp; +0xf4 and +0x104
// are its field_f4 and field_104.
// FUNCTION: STARFLEETOP 0x0048e1fa
void __fastcall fn_0048e1fa( tShuttleConversionEntry *entry )
{
	*((bool *)entry + 0x104) = true;
	(*(tShuttleConversionEntry_source **)((char *)entry + 0xf4))->vfunction4();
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

// FUNCTION: STARFLEETOP 0x0048e301
void tShuttleConversionPanel::vfunction4()
{
	double now = g_00c7c148;
	if (now - m_10 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	m_10 = (double)pRate->vfunction7() / (double)pRate->field_20 * 109991.0 + now;

	if (!m_60)
	{
		fn_0048e372();
		fn_0048edf6();
	}
	else
		fn_0048ea58();
}
