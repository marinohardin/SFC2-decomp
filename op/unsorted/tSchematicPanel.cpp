//	tSchematicPanel.cpp: tSchematicPanel.
// Evidence:  RTTI and vtable class names (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tSFCRadio.h"
#include "Tiger/tcglue.h"

class fn_004d3ef7_object;
class fn_004d3609_record;

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
void fn_004d3609( fn_004d3609_record* arg1, long arg2, long arg3 );
void fn_004d37d3( long arg1, long arg2 );
void fn_007364c0( char* aDest, const char* aSource );
void fn_007364d0( char* aDest, const char* aSource );
// HYPOTHESIS: names indexed by the value c_tSchematicPanel_Field118's slot 3 returns; the last,
// 43, is "UNKNOWN".
extern char* g_0083d2a0[];

// HYPOTHESIS: the object at tSchematicPanel +0x118, seen only through the slots 0x004a5e32 and
// 0x004a6095 call; its class is not known. Slot n is vfunction(n+1).
class c_tSchematicPanel_Field118
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual long vfunction4();	// an index into g_0083d2a0
	virtual long vfunction5();
	virtual void vfunction6();
	virtual char* vfunction7();	// an object with a fn_004d3609_record at +0x1c0
	virtual void vfunction8();
	virtual void vfunction9( tVarButtonGroup* group );
	virtual void vfunction10( tVarButtonGroup* group );
	virtual void vfunction11( tVarButtonGroup* group );
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20( long arg1 );
};

// HYPOTHESIS: only the members the functions below use are declared, and any base class is left
// out; the member names are their offsets. Slot n of the vftable (0x007a0f3c) is vfunction(n+1).
class tSchematicPanel
{
public:
	virtual ~tSchematicPanel();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	// HYPOTHESIS: a member of this class, by its address and the members it uses.
	void fn_004a6069( const char* text );

	long m_04;
	long m_08;
	long m_0c;
	long m_10;	// HYPOTHESIS: the parent the controls are made under
	long m_14;
	// HYPOTHESIS: control names, as fn_004d3340 takes one.
	const char* m_psz18;
	char m_1c[0x3c];
	const char* m_psz58;
	const char* m_psz5c;
	char m_60[0x3c];
	char m_9c[0x3c];
	char m_d8[0x3c];
	bool m_114;	// HYPOTHESIS: the schematic's controls are made
	bool m_115;	// HYPOTHESIS: the control m_psz58 names is made
	c_tSchematicPanel_Field118* m_118;
};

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
				m_118->vfunction9(group);
				((tVisGroup*) group)->fn_0067d6a0(0);
				((tVisGroup*) group)->vfunction41(m_14);
				fn_004d3ef7_object* object = fn_004d3232((long) m_d8, (long) m_1c, (long) parent, 0, 0);
				group = dynamic_cast<tVarButtonGroup*>((tVisObject*) object);
				m_118->vfunction10(group);
				if (group)
				{
					((tVisGroup*) group)->fn_0067d6a0(0);
					((tVisGroup*) group)->vfunction41(m_14);
				}
			}
			if (parent)
			{
				group = dynamic_cast<tVarButtonGroup*>((tVisObject*) parent);
				m_118->vfunction11(group);
				if (group)
				{
					((tVisGroup*) group)->fn_0067d6a0(0);
					((tVisGroup*) group)->vfunction41(m_14);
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

// FUNCTION: STARFLEETOP 0x004a6069
void tSchematicPanel::fn_004a6069( const char* text )
{
	fn_004d37d3((long) m_psz18, (long) text);
	fn_004d37d3((long) m_psz58, (long) text);
	fn_007364c0(m_1c, text);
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
			fn_007364d0(m_60, g_0083d2a0[index]);
			clib::strcpy(m_9c, "HULL_");
			fn_007364d0(m_9c, g_0083d2a0[index]);
			clib::strcpy(m_d8, "WEAPONS_");
			vfunction4();
		}
		else
		{
			clib::strcpy(m_60, "HORIZONTALS_");
			clib::strcpy(m_9c, "HULL_");
			clib::strcpy(m_d8, "WEAPONS_");
			char* object = m_118->vfunction7();
			if (object)
			{
				char name[52];
				m_08 = m_118->vfunction5();
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_60, (long) name);
				fn_007364c0(m_60, name);
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_9c, (long) name);
				fn_007364c0(m_9c, name);
				fn_004d3609((fn_004d3609_record*) (object + 0x1c0), (long) m_d8, (long) name);
				fn_007364c0(m_d8, name);
				vfunction4();
			}
			else if (index == 43)
			{
				clib::strcpy(m_60, "HORIZONTALS_");
				fn_007364d0(m_60, g_0083d2a0[43]);
				clib::strcpy(m_9c, "HULL_");
				fn_007364d0(m_9c, g_0083d2a0[43]);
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
