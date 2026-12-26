#define TA3WEAPONBUTTON_OWN_UNIT	// MATCH-ONLY: see unsorted/tA3WeaponButton.h
#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tSurface.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004c9951_owner.h"
#include "unsorted/tArcButton.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tScrollBar.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include <string.h>

void __cdecl fn_007364c0(char *aDest, const char *aSource);
void __cdecl fn_007364d0(char *aDest, const char *aSource);

extern float g_007a166c;
extern tUIStage g_0092e4a0;
// The assets' names: "NO_WEAPON", "SINGLE_WEAPON", "DUAL_WEAPON", "TRIPLE_WEAPON", "QUAD_WEAPON".
extern const char *g_008558c8[];

// MATCH-ONLY: written here for the claims, as unsorted/tA3WeaponButton.h has it for other units.
// FUNCTION: STARFLEETOP 0x004c9dc5
// FUNCTION: STARFLEETOP 0x004d6078
inline tA3WeaponButton::~tA3WeaponButton()
{
}

// FUNCTION: STARFLEETOP 0x004d6033
tA3WeaponButton::tA3WeaponButton()
{
	field_1fc = 0;
	field_200 = 0;
	for (int i = 0; i < 10; i++)
	{
		field_204[i] = 0;
	}
	field_22c[0] = 0;
	field_230 = 0;
}

// FUNCTION: STARFLEETOP 0x004d608d
void tA3WeaponButton::vfunction48( int arg )
{
	if (field_194 == 1 && field_184 != 1)
	{
		field_194 = 0;
		fn_0045f4c2();
	}
	tWeaponButtonBase::vfunction48(arg);
	if (field_184 == 1)
	{
		if ((field_1bc > 0.8 && !field_17c) || field_1bc == 1.0)
		{
			vfunction49(true);
			field_190 = 13;
		}
		else
		{
			vfunction49(false);
			field_190 = 0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004d6120
void tA3WeaponButton::vfunction54( int n )
{
	int old = field_190;
	if ((old != 0 && field_184 != 1) || field_194 == 1)
	{
		if (field_194)
			field_194 = 0;
		field_190 = 0;
		vfunction49( false );
		if (field_198 >= 0x2c && field_198 <= 0x32)
		{
			if ((old > 6 && field_190 <= 6) || (old > 4 && field_190 <= 4))
				vfunction61();
		}
		else if (field_198 >= 0xd && field_198 <= 0x11)
		{
			if (old > 7 || (old > 6 && field_190 <= 6))
				vfunction61();
		}
		else if (old > 7)
		{
			vfunction61();
		}
		fn_0045f4c2();
	}
}

// MATCH-ONLY: a helper the original inlined, so the value is loaded before the division.
inline float ArrayEntry( const float *values, int i )
{
	return values[i];
}

// FUNCTION: STARFLEETOP 0x004d61cd
void tA3WeaponButton::vfunction8( const tRect *area )
{
	if (!field_17c && field_14 && area && (field_40 & 1))
	{
		tObjBase::vfunction8(area);
		if (field_1cc)
			field_14->fn_00675280(field_1cc, field_3C.x, field_3C.y, area, 0, 1);
		if (field_1c8)
		{
			tRect r = field_34;
			float max = field_1b8;
			r.right = (short)((max < g_007a166c ? 0.0f : ArrayEntry(field_1a4, 0) / max) * field_19c + r.left);
			r.mClip(area);
			field_14->fn_00675280(field_1c8, field_3C.x, field_3C.y, &r, 0, 1);
		}
	}
	else if (field_17c == 1)
	{
		tControl::vfunction18();
	}
}

// FUNCTION: STARFLEETOP 0x004d62c3
void tA3WeaponButton::vfunction49( bool a )
{
	field_17c = a;
	if (a)
		tControl::vfunction18();
	else
		vfunction50();
	fn_0045f4c2();
	if (field_1fc)
		field_1fc->vfunction49( a );
	if (field_200 && field_234 > -1)
		field_200->vfunction49( a );
	for (int i = 0; i < 10; i++)
	{
		if (field_204[i])
			field_204[i]->vfunction49( a );
	}
}

// FUNCTION: STARFLEETOP 0x004d6341
void tA3WeaponButton::vfunction1( long param_1 )
{
	switch (param_1)
	{
	case 1:
		vfunction15(false);
		break;
	case 2:
		vfunction15(true);
		return;
	case 3:
		break;
	default:
		return;
	}
	tValueWeaponStat *stat = dynamic_cast<tValueWeaponStat *>(field_0x4);
	if (stat)
	{
		// HYPOTHESIS: as in tVariableBtn's (0x004d50a0), the second value is read from a copy of
		// the whole stat.
		vfunction54(stat->m18.m04);
		vfunction21(((tWeaponStat)*stat).m0c);
		vfunction57(0, stat->m18.get_m10(0));
		vfunction58(stat->m18.get_m2c());
		vfunction59(stat->m18.get_m24());
		vfunction56(stat->m18.m28);
		vfunction63(stat->m18.m30);
		for (int i = 0; i < 10; i++)
		{
			vfunction64(i, stat->m18.m38[i]);
		}
	}
}

// FUNCTION: STARFLEETOP 0x004d6449
void tA3WeaponButton::vfunction62( const char *first, const char *second )
{
	if (!field_22c[0])
	{
		const char *old = m08.mCharStr(0);
		strncpy(field_22c, old + 4, 3);
	}
	tString name(first);
	name = name + ".";
	name = name + second;
	m08 = name;
	fn_Rejoin();
}

// FUNCTION: STARFLEETOP 0x004d6501
void tA3WeaponButton::vfunction51( tIndividualShipSystem *system )
{
	if (!field_230)
	{
		field_230 = dynamic_cast<tVarButtonGroup *>((tObjBase *)field_0C);
	}
	tVariableBtn::vfunction51( system );

	char name[0x40];
	if (!field_1fc)
	{
		if (field_230)
		{
			fn_007364c0(name, "Arc");
			fn_007364d0(name, field_22c);
			field_1fc = dynamic_cast<tArcButton *>(field_230->fn_004bec6b(name));
		}
	}
	if (field_1fc && field_188)
	{
		// HYPOTHESIS: 0x004c9951 is a member of tArcButton; fn_004c9951_owner.h declares it on a
		// class of its own.
		((fn_004c9951_owner *)field_1fc)->fn_004c9951(field_188->vfunction129());
	}
	if (!field_200)
	{
		if (field_230)
		{
			fn_007364c0(name, "Defense");
			fn_007364d0(name, field_22c);
			field_200 = dynamic_cast<tA3WpPnlBtn *>(field_230->fn_004bec6b(name));
		}
		if (field_200)
			field_200->vfunction52(0, this);
	}
	if (!field_204[1])
	{
		fn_007364c0(name, "Group1Wp");
		fn_007364d0(name, field_22c);
		field_204[1] = dynamic_cast<tA3WpPnlBtn *>(field_230->fn_004bec6b(name));
		if (field_204[1])
			field_204[1]->vfunction52(1, this);
		name[5] = '2';
		field_204[2] = dynamic_cast<tA3WpPnlBtn *>(field_230->fn_004bec6b(name));
		if (field_204[2])
			field_204[2]->vfunction52(2, this);
		name[5] = '3';
		field_204[3] = dynamic_cast<tA3WpPnlBtn *>(field_230->fn_004bec6b(name));
		if (field_204[3])
			field_204[3]->vfunction52(3, this);
		name[5] = '4';
		field_204[4] = dynamic_cast<tA3WpPnlBtn *>(field_230->fn_004bec6b(name));
		if (field_204[4])
			field_204[4]->vfunction52(4, this);
	}
	if (field_1c0 < 0)
		field_1c0 = 0;
	// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares both
	// with other types.
	tValueBtnAsset *asset = (tValueBtnAsset *)g_00c69100.fn_00677060( (unsigned int)g_0092e4a0.fn_004d4687( (long)g_008558c8[field_1c0] ) );
	// HYPOTHESIS: the sprite control's first vector holds image ids.
	field_1cc = (c_tScrollBar_FieldA8 *)g_00c69100.fn_00677380( (unsigned int)asset->field_11C.field_08.m_first[0] );
	if (field_1cc)
	{
		tRect r;
		r.left = field_3C.x - field_1cc->field_04;
		r.top = field_3C.y - field_1cc->field_06;
		r.right = field_1cc->field_00 + r.left;
		r.bottom = field_1cc->field_02 + r.top;
		field_34.fn_004c000f( &r );
		fn_0045f4c2();
	}
	vfunction1(3);
}

// FUNCTION: STARFLEETOP 0x004d67f3
void tA3WeaponButton::vfunction63( int n )
{
	field_234 = n;
	if (field_200)
	{
		if (n == -1)
			field_200->vfunction49( true );
		else
		{
			field_200->vfunction49( field_17c );
			field_200->vfunction51( n );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004d683d
void tA3WeaponButton::fn_004d683d(int param_1, int param_2)
{
	field_238[param_1] = param_2;
	if (field_204[param_1])
	{
		field_204[param_1]->vfunction51(param_2);
	}
}

// The adjustor thunk of the deleting destructor, in the other base's vftable.
// FUNCTION: STARFLEETOP 0x004d6e94 ??_EtA3WeaponButton@@WBBA@AEPAXI@Z
