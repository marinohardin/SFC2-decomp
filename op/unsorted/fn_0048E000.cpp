//	fn_0048E000.cpp: brings the shuttle conversion panel's rows in line with the ship's conversions.
// Unit:      unsorted/fn_0048E000.cpp
// Functions: 0x0048e372 to 0x0048e372, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tSeqScene.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tShuttleConversionEntry.h"
#include "unsorted/tShuttleConversionPanel.h"

extern tEntityMgr g_008e1060;
extern tObjBase *g_00916f78;
void fn_004d33d4( long arg1, tString arg2 );

// MATCH-ONLY: the original pushes both words without widening them, so the parameters of 0x0048e947
// are short there; its claim spells them int. The cast keeps the claimed name.
typedef void (tShuttleConversionEntry::*fn_0048e947_short)( short x, short y );
#define FN_0048E947( entry, x, y ) \
	((entry)->*(fn_0048e947_short)&tShuttleConversionEntry::fn_0048e947)( x, y )

// Each of the first four blocks finds the bay's first unfinished conversion of one kind and makes,
// keeps or deletes that kind's row; the next four delete the finished rows and place the others.
// FUNCTION: STARFLEETOP 0x0048e372
void tShuttleConversionPanel::fn_0048e372()
{
	unsigned short row = 0;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship && ship->field_0xad4)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89();
		if (bay)
		{
			unsigned short i;
			tShuttleConversionBase *conversion;

			i = 0;
			conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			while (conversion && (conversion->vfunction8() != 1 || conversion->vfunction7()))
			{
				i++;
				conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			}
			if (m_18 && (!conversion || ((tShuttleConversionEntry *)m_18)->field_f4 != conversion))
			{
				delete m_18;
				m_18 = 0;
			}
			if (conversion && !m_18)
				m_18 = (tSeqScene *)new tShuttleConversionEntry(conversion, g_00916f78, 1, 32000, 32000);

			i = 0;
			conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			while (conversion && (conversion->vfunction8() != 3 || conversion->vfunction7()))
			{
				i++;
				conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			}
			if (m_20 && (!conversion || ((tShuttleConversionEntry *)m_20)->field_f4 != conversion))
			{
				delete m_20;
				m_20 = 0;
			}
			if (conversion && !m_20)
				m_20 = (tSeqScene *)new tShuttleConversionEntry(conversion, g_00916f78, 2, 32000, 32000);

			i = 0;
			conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			while (conversion && (conversion->vfunction8() != 2 || conversion->vfunction7()))
			{
				i++;
				conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			}
			if (m_1c && (!conversion || ((tShuttleConversionEntry *)m_1c)->field_f4 != conversion))
			{
				delete m_1c;
				m_1c = 0;
			}
			if (conversion && !m_1c)
				m_1c = (tSeqScene *)new tShuttleConversionEntry(conversion, g_00916f78, 3, 32000, 32000);

			i = 0;
			conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			while (conversion && (conversion->vfunction8() != 4 || conversion->vfunction7()))
			{
				i++;
				conversion = (tShuttleConversionBase *)bay->vfunction138(i);
			}
			if (m_24 && (!conversion || ((tShuttleConversionEntry *)m_24)->field_f4 != conversion))
			{
				delete m_24;
				m_24 = 0;
			}
			if (conversion && !m_24)
				m_24 = (tSeqScene *)new tShuttleConversionEntry(conversion, g_00916f78, 4, 32000, 32000);

			if (m_18 && ((tShuttleConversionEntry *)m_18)->fn_0048e98b())
			{
				delete m_18;
				m_18 = 0;
			}
			else if (m_18)
			{
				FN_0048E947((tShuttleConversionEntry *)m_18, m_48[row], m_40[row]);
				row++;
			}
			if (m_20 && ((tShuttleConversionEntry *)m_20)->fn_0048e98b())
			{
				delete m_20;
				m_20 = 0;
			}
			else if (m_20)
			{
				FN_0048E947((tShuttleConversionEntry *)m_20, m_48[row], m_40[row]);
				row++;
			}
			if (m_1c && ((tShuttleConversionEntry *)m_1c)->fn_0048e98b())
			{
				delete m_1c;
				m_1c = 0;
			}
			else if (m_1c)
			{
				FN_0048E947((tShuttleConversionEntry *)m_1c, m_48[row], m_40[row]);
				row++;
			}
			if (m_24 && ((tShuttleConversionEntry *)m_24)->fn_0048e98b())
			{
				delete m_24;
				m_24 = 0;
			}
			else if (m_24)
			{
				FN_0048E947((tShuttleConversionEntry *)m_24, m_48[row], m_40[row]);
				row++;
			}

			long id = ((tObject_00525081 *)&g_008e1060)->fn_00525081();
			int count = fn_004a9f1d(id, 0);
			char szCount[0x20];
			_itoa(count, szCount, 10);
			tString text(szCount);
			fn_004d33d4(0x1008a, text);
			m_28 = false;
		}
	}
}
