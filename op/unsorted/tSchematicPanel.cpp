//	tSchematicPanel.cpp: tSchematicPanel.
// Evidence:  RTTI and vtable class names (original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tSFCRadio.h"
#include "Tiger/tcglue.h"

class fn_004d3ef7_object;
class fn_004d3609_record;

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d3609( fn_004d3609_record* arg1, long arg2, long arg3 );
void fn_004d37d3( long arg1, long arg2 );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );
// HYPOTHESIS: names indexed by the value tShadowShip's slot 3 returns; the last,
// 43, is "UNKNOWN".
extern char* g_0083d2a0[];
// HYPOTHESIS: a control name; its text is not known here.
extern char g_00843fa4[];

#include "unsorted/tSchematicPanel.h"
#include "unsorted/tShadowBase.h"

// HYPOTHESIS: a global matrix at 0x00917da0; its name is not known.
// FUNCTION: STARFLEETOP 0x004a5d1d
// FUNCTION: STARFLEETOP 0x004a5d2e
tMatrix gMatrix_00917da0;

// FUNCTION: STARFLEETOP 0x004a5d40
tSchematicPanel::tSchematicPanel()
{
	m_04 = -1;
	m_0c = 0;
	m_08 = -2;
	m_10 = 0;
	m_114 = false;
	m_115 = false;
	fn_004d31b2((long) g_00843fa4, 0);
	fn_004d3340(g_00843fa4);
}

// FUNCTION: STARFLEETOP 0x004a5daa
// FUNCTION: STARFLEETOP 0x004a5dc6
tSchematicPanel::~tSchematicPanel()
{
	fn_004d3306((long) g_00843fa4);
	delete m_118;
}

// FUNCTION: STARFLEETOP 0x004a5e32
void tSchematicPanel::vfunction4()
{
	if (!m_115)
	{
		m_115 = true;
		fn_004d3232((long) m_psz58, (long) m_1c, m_10, 0, 0);
		fn_004d3331(m_psz58);
	}
	if (m_118)
	{
		if (!m_114)
		{
			fn_004d3ef7_object* parent = fn_004d3232((long) m_psz18, (long) m_1c, m_10, 0, 0);
			if (parent)
				fn_004d3232((long) m_60, (long) m_1c, (long) parent, 0, 0);
			// HYPOTHESIS: the reduced tVarButtonGroup does not derive from tVisGroup yet, hence
			// the casts below.
			tVarButtonGroup* group = 0;
			if (parent)
			{
				fn_004d3ef7_object* object = fn_004d3232((long) m_9c, (long) m_1c, (long) parent, 0, 0);
				group = dynamic_cast<tVarButtonGroup*>((tVisObject*) object);
			}
			if (m_psz5c)
			{
				tSFCRadio* radio = dynamic_cast<tSFCRadio*>((tVisObject*) fn_004d3232((long) m_psz5c, (long) m_1c, (long) parent, 0, 0));
				if (radio)
				{
					radio->vfunction41(2);
					m_118->vfunction20(0);
				}
			}
			if (group)
			{
				m_118->vfunction9((long) group);
				((tVisGroup*) group)->fn_0067d6a0(0);
				((tVisGroup*) group)->vfunction41((long) m_psz14);
				fn_004d3ef7_object* object = fn_004d3232((long) m_d8, (long) m_1c, (long) parent, 0, 0);
				group = dynamic_cast<tVarButtonGroup*>((tVisObject*) object);
				m_118->vfunction10((long) group);
				if (group)
				{
					((tVisGroup*) group)->fn_0067d6a0(0);
					((tVisGroup*) group)->vfunction41((long) m_psz14);
				}
			}
			if (parent)
			{
				group = dynamic_cast<tVarButtonGroup*>((tVisObject*) parent);
				m_118->vfunction11((long) group);
				if (group)
				{
					((tVisGroup*) group)->fn_0067d6a0(0);
					((tVisGroup*) group)->vfunction41((long) m_psz14);
				}
				m_114 = true;
			}
		}
		if (m_0c == 1)
		{
			fn_004d3331(m_psz18);
			fn_004d3340(m_psz58);
		}
		else if (m_0c == 0)
		{
			fn_004d3331(m_psz58);
			fn_004d3340(m_psz18);
		}
	}
}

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

// FUNCTION: STARFLEETOP 0x004a6048
void tSchematicPanel::fn_004a6048()
{
	if (m_118)
	{
		m_118->fn_00401038(0);
		m_04 = -1;
		m_08 = -2;
	}
}

// FUNCTION: STARFLEETOP 0x004a6069
void tSchematicPanel::fn_004a6069( const char* text )
{
	fn_004d37d3((long) m_psz18, (long) text);
	fn_004d37d3((long) m_psz58, (long) text);
	strcpy(m_1c, text);
}

// FUNCTION: STARFLEETOP 0x004a6095
void tSchematicPanel::vfunction7()
{
	if (!m_118)
		return;
	vfunction5();
	m_0c = 1;
	long index = m_118->vfunction4();
	if (index >= 0 && index < 44)
	{
		m_04 = index;
		vfunction6();
		m_114 = false;
		if (index > 24 && index != 43)
		{
			clib::strcpy(m_60, "HORIZONTALS_");
			strcat(m_60, g_0083d2a0[index]);
			clib::strcpy(m_9c, "HULL_");
			strcat(m_9c, g_0083d2a0[index]);
			clib::strcpy(m_d8, "WEAPONS_");
			vfunction4();
		}
		else
		{
			clib::strcpy(m_60, "HORIZONTALS_");
			clib::strcpy(m_9c, "HULL_");
			clib::strcpy(m_d8, "WEAPONS_");
			char* object = (char*) m_118->vfunction7();
			if (object)
			{
				char name[52];
				m_08 = m_118->vfunction5();
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_60, (long) name);
				strcpy(m_60, name);
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_9c, (long) name);
				strcpy(m_9c, name);
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_d8, (long) name);
				strcpy(m_d8, name);
				vfunction4();
			}
			else if (index == 43)
			{
				clib::strcpy(m_60, "HORIZONTALS_");
				strcat(m_60, g_0083d2a0[43]);
				clib::strcpy(m_9c, "HULL_");
				strcat(m_9c, g_0083d2a0[43]);
				clib::strcpy(m_d8, "WEAPONS_");
				vfunction4();
			}
		}
	}
	else
	{
		m_04 = -1;
		m_08 = -1;
		clib::strcpy(m_60, "");
		clib::strcpy(m_9c, "");
		clib::strcpy(m_d8, "");
		if (m_0c)
			vfunction6();
		m_0c = 0;
		vfunction4();
	}
}
