#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tSurface.h"
#include <string.h>

extern float g_007a166c;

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
	Rejoin();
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
