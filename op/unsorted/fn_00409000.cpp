// Unit:      unsorted/fn_00409000.cpp
// Functions: 0x00409793 to 0x00409793, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define TSHIPSYSTEMS_SPECS_SETTERS	// MATCH-ONLY: only this unit passes the slots 162, 163, 166 and 167 their argument
#define TSHUTTLEBAYSYSTEM_SLOT100_TAKES_INT	// MATCH-ONLY: the same for the shuttle bay's slot 100
#include "Tiger/tgStrMgr.h"
#include "unsorted/fn_00407db2_Object.h"
#include "unsorted/fn_00409793.h"
#include "unsorted/fn_0040a5f5_Object.h"
#include "unsorted/fn_0040a941_owner.h"
#include "unsorted/fn_0040f9ea.h"
#include "unsorted/fn_00419be0_owner.h"
#include "unsorted/fn_0043bb7d_owner.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tScienceOfficerSystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tSystemCreationInfo.h"

extern int g_0090b518;
extern tStrMgrCore g_008f5118;
extern const char g_0083b344[];
extern const char g_0083b348[];
extern const char g_0083b34c[];
extern const char g_0083b350[];
extern const char g_0083b354[];
extern const char g_0083b35c[];
extern const char g_0083b364[];
extern const char g_0083b36c[];
extern const char g_0083b374[];
extern const char g_0083b378[];
extern const char g_0083b380[];
extern const char g_0083b388[];
extern const char g_0083b390[];
extern const char g_0083b394[];
extern const char g_0083b398[];
extern const char g_0083b39c[];
extern const char g_0083b3a0[];
extern const char g_0083b3a4[];
extern const char g_0083b3a8[];
extern const char g_0083b3ac[];
extern const char g_0083b3b0[];

// HYPOTHESIS: inline readers of the specs' members: the original copies the float through the FPU
// and loads a whole dword where only its low word or byte is used, as it does with an inline
// function's result. The original names are not known.
inline long fn_inline_get(const long &member) { return member; }
inline float fn_inline_get(const float &member) { return member; }
inline char fn_inline_get(const char &member) { return member; }

// HYPOTHESIS: an inline writer: the original forms the entry's address before it stores the four values.
inline void fn_inline_set(tSystemCreationInfo &info, long level, long kind, long count)
{
	info.m04 = level;
	info.m08 = level;
	info.m0c = kind;
	info.m10 = count;
}

// Makes a ship from its specs: the entity, its name and every system the specs give a level for.
// HYPOTHESIS: the parameter types are the header's: loadModel is read as a byte and name is a text
// or 0, which takes the place of an empty random name.
// FUNCTION: STARFLEETOP 0x00409793
tObject_0042496f *fn_00409793(tShipSpecs *specs, int id, int loadModel, int name, int value)
{
	tEntityShip *ship = new tEntityShip;
	ship->fID = id;
	g_0090b518 = 2;
	if (!ship)
		return 0;

	((fn_00419be0_owner *)ship)->fn_00419bd3(value);
	ship->field_1c0.fn_00408bc8((fn_004082c3_Source *)specs);
	ship->field_934 = fn_inline_get(specs->m_378);
	ship->field_938 = fn_inline_get(specs->m_5e0);
	*(int *)ship->pad93c = fn_inline_get(specs->m_5e4);
	ship->field_944 = fn_inline_get(specs->m_37c);
	ship->vfunction54(fn_inline_get(specs->m_384));

	char *className = specs->m_14;
	ship->fn_00419d82(className);
	if (fn_0040f9ea(className, (char *)g_0083b3b0) && fn_0040f9ea(className, (char *)g_0083b3ac)
		&& fn_0040f9ea(className, (char *)g_0083b3a8) && fn_0040f9ea(className, (char *)g_0083b3a4)
		&& fn_0040f9ea(className, (char *)g_0083b3a0) && fn_0040f9ea(className, (char *)g_0083b39c)
		&& fn_0040f9ea(className, (char *)g_0083b398) && fn_0040f9ea(className, (char *)g_0083b394)
		&& fn_0040f9ea(className, (char *)g_0083b390) && fn_0040f9ea(className, (char *)g_0083b388)
		&& fn_0040f9ea(className, (char *)g_0083b380) && fn_0040f9ea(className, (char *)g_0083b378)
		&& fn_0040f9ea(className, (char *)g_0083b374) && fn_0040f9ea(className, (char *)g_0083b36c)
		&& fn_0040f9ea(className, (char *)g_0083b364) && fn_0040f9ea(className, (char *)g_0083b35c)
		&& fn_0040f9ea(className, (char *)g_0083b354))
	{
		if (fn_0040f9ea(className, (char *)g_0083b350) && fn_0040f9ea(className, (char *)g_0083b34c)
			&& fn_0040f9ea(className, (char *)g_0083b348))
		{
			tString randomName(g_008f5118.mGetRandStr(className));
			randomName.mEndStrAt(0x20);
			if (name && !fn_0040f9ea(randomName.mCharStr(0), (char *)g_0083b344))
				ship->vfunction43((char *)name);
			else
				ship->vfunction43(randomName.mCharStr(0));
		}
		else
			ship->fClassification |= 0x200;
	}
	else
		ship->fClassification |= 8;

	ship->field_86c = fn_inline_get(specs->m_0c);
	tSystemCreationInfo info[8];
	ship->fn_00419be7(fn_inline_get(specs->m_10));
	ship->fn_00419c3e(fn_inline_get(specs->m_34));
	tShipSystems *systems = (tShipSystems *)ship->field_ad4;
	ship->fn_00419aa0(fn_inline_get(specs->m_380));

	int level;
	int count;
	int i;

	fn_inline_set(info[0], fn_inline_get(specs->m_628) << 7, 0x60, 1);
	systems->vfunction55(0x60, 0xc, (int *)info, 1);

	count = 0;
	level = fn_inline_get(specs->m_5d0) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x49, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5d4) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x4a, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5d8) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x4b, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5e8) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x4c, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5ec) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x4d, 1);
		count++;
	}
	if (count > 0)
		systems->vfunction55(0x48, 0x12, (int *)info, count);

	fn_inline_set(info[0], 0, 0x63, 1);
	fn_inline_set(info[1], 0, 0x68, 1);
	fn_inline_set(info[2], 0, 0x64, 1);
	fn_inline_set(info[3], 0, 0x65, 1);
	fn_inline_set(info[4], 0, 0x66, 1);
	fn_inline_set(info[5], 0, 0x67, 1);
	fn_inline_set(info[6], 0, 0x69, 1);
	systems->vfunction55(0x62, 0x28, (int *)info, 7);

	fn_0040a5f5_Object *weaponsOfficer = (fn_0040a5f5_Object *)systems->vfunction79();
	if (weaponsOfficer)
	{
		weaponsOfficer->fn_0040a5f5(fn_inline_get(specs->m_55c));
		weaponsOfficer->field_0x100 = fn_inline_get(specs->m_55c);
		weaponsOfficer->field_0xfc = fn_inline_get(specs->m_560);
	}
	tHelmOfficerSystem *helmOfficer = (tHelmOfficerSystem *)systems->vfunction80();
	if (helmOfficer)
	{
		helmOfficer->field_b8 = (char)fn_inline_get(specs->m_388);
		helmOfficer->fn_0043bb91(fn_inline_get(specs->m_38c));
		((fn_0043bb7d_owner *)helmOfficer)->fn_0043bb7d(fn_inline_get(specs->m_620));
	}
	ship->field_acc = fn_inline_get(specs->m_390);
	ship->field_ad0 = fn_inline_get(specs->m_3a0);
	tScienceOfficerSystem *scienceOfficer = (tScienceOfficerSystem *)systems->vfunction83();
	if (scienceOfficer)
		scienceOfficer->fn_0043c79f(fn_inline_get(specs->m_61c));

	for (i = 0x31; i <= 0x3a; i++)
	{
		const fn_00401862_entry &entry = specs->m_3c8[i - 0x31];
		if (fn_inline_get(entry.m04) != -1)
			systems->vfunction56((int)ship, fn_inline_get(entry.m04), fn_inline_get(entry.m00),
				fn_inline_get(entry.m08), i, fn_inline_get(entry.m0c));
	}
	for (i = 0x3b; i <= 0x49; i++)
	{
		const fn_00401862_entry &entry = specs->m_3c8[i - 0x31];
		if (fn_inline_get(entry.m04) != -1)
			systems->vfunction56((int)ship, fn_inline_get(entry.m04), fn_inline_get(entry.m00),
				fn_inline_get(entry.m08), i, fn_inline_get(entry.m0c));
	}

	level = fn_inline_get(specs->m_5f4) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x50, 1);
		fn_004a9803_Object *bridge = (fn_004a9803_Object *)systems->vfunction55(0x4f, 0, (int *)info, 1);
		if (bridge)
		{
			bridge->fn_00437a2f((short)fn_inline_get(specs->m_398), true);
			*(short *)bridge->pad9a = (short)fn_inline_get(specs->m_398);
			bridge->field_98 = (short)fn_inline_get(specs->m_39c);
		}
	}

	count = 0;
	level = fn_inline_get(specs->m_610) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x5a, 1);
		count++;
	}
	level = fn_inline_get(specs->m_614) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x5b, 1);
		count++;
	}
	level = fn_inline_get(specs->m_60c) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x5c, 1);
		count++;
	}
	if (count > 0)
	{
		tSensorGroupSystem *sensors = (tSensorGroupSystem *)systems->vfunction55(0x59, 5, (int *)info, count);
		sensors->fn_0043e359((char)fn_inline_get(specs->m_618));
	}

	level = fn_inline_get(specs->m_624) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x5e, 1);
		systems->vfunction55(0x5d, 0x25, (int *)info, 1);
	}

	count = 0;
	level = fn_inline_get(specs->m_5b8) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x43, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5bc) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x44, 1);
		count++;
	}
	level = fn_inline_get(specs->m_5c0) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x45, 1);
		count++;
	}
	if (count > 0)
		systems->vfunction55(0x42, 8, (int *)info, count);

	systems->vfunction162(((fn_00407db2_Object *)specs)->fn_00407e00());
	systems->vfunction163(((fn_00407db2_Object *)specs)->fn_00407e07());
	systems->vfunction164(((fn_00407db2_Object *)specs)->fn_00407e0e());
	systems->vfunction167(((fn_00407db2_Object *)specs)->fn_00407e15());
	systems->vfunction168(((fn_00407db2_Object *)specs)->fn_00407e1c());
	systems->vfunction169(((fn_00407db2_Object *)specs)->fn_00407e23());

	fn_inline_set(info[0], fn_inline_get(specs->m_600) << 7, 0x55, 1);
	systems->vfunction55(0x55, 0xd, (int *)info, 1);

	level = fn_inline_get(specs->m_604) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x58, 1);
		systems->vfunction55(0x56, 0xe, (int *)info, 1);
	}

	level = fn_inline_get(specs->m_578) << 7;
	if (level > 0 || fn_inline_get(specs->m_5a0) > 0)
	{
		fn_inline_set(info[0], level, 0x40, 1);
		tShuttleBaySystem *shuttleBay = (tShuttleBaySystem *)systems->vfunction55(0x40, 0x10, (int *)info, 1);
		if (shuttleBay)
		{
			shuttleBay->vfunction101(fn_inline_get(specs->m_5a0));
			shuttleBay->vfunction123(fn_inline_get(specs->m_580));
			shuttleBay->vfunction124(fn_inline_get(specs->m_580));
			shuttleBay->vfunction125(fn_inline_get(specs->m_584));
			shuttleBay->vfunction128(fn_inline_get(specs->m_598));
			shuttleBay->vfunction129(fn_inline_get(specs->m_588));
			shuttleBay->vfunction130(fn_inline_get(specs->m_590));
			shuttleBay->field_9c = fn_inline_get(specs->m_57c);
			level = fn_inline_get(specs->m_5a4[0]) + fn_inline_get(specs->m_5a4[1])
				+ fn_inline_get(specs->m_5a4[2]) + fn_inline_get(specs->m_5a4[3]);
			if (level > 0)
			{
				fn_inline_set(info[0], level, 0x1e, 1);
				for (i = 0; i < 4; i++)
				{
					shuttleBay->vfunction131(i, fn_inline_get(specs->m_5a4[i]));
					shuttleBay->vfunction132(i, fn_inline_get(specs->m_5a4[i]));
					shuttleBay->vfunction133(i, fn_inline_get(specs->m_5a4[i]));
					shuttleBay->vfunction113(i, ((fn_0040a941_owner *)specs)->fn_0040a98a(i));
				}
			}
		}
	}

	level = fn_inline_get(specs->m_5fc) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x54, 1);
		systems->vfunction55(0x54, 0x19, (int *)info, 1);
	}
	level = fn_inline_get(specs->m_5f0) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x4e, 1);
		systems->vfunction55(0x4e, 0x18, (int *)info, 1);
	}
	level = fn_inline_get(specs->m_558) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x3e, 1);
		systems->vfunction55(0x3e, 0x30, (int *)info, 1);
	}
	level = fn_inline_get(specs->m_5c4) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x46, 1);
		systems->vfunction55(0x46, 0x1b, (int *)info, 1);
	}

	count = 0;
	level = fn_inline_get(specs->m_3ac[0]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x37, 1);
		count++;
	}
	level = fn_inline_get(specs->m_3ac[1]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x38, 1);
		count++;
	}
	level = fn_inline_get(specs->m_3ac[2]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x39, 1);
		count++;
	}
	level = fn_inline_get(specs->m_3ac[3]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x3a, 1);
		count++;
	}
	level = fn_inline_get(specs->m_3ac[4]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x3b, 1);
		count++;
	}
	level = fn_inline_get(specs->m_3ac[5]) << 7;
	if (level > 0)
	{
		fn_inline_set(info[count], level, 0x3c, 1);
		count++;
	}
	if (count > 0)
		systems->vfunction55(0x36, 0x1c, (int *)info, count);

	if (fn_inline_get(specs->m_3c4) > 0)
	{
		fn_inline_set(info[0], 0, 0x3d, 1);
		tCloakSystem *cloak = (tCloakSystem *)systems->vfunction55(0x3d, 0x24, (int *)info, 1);
		if (cloak)
			cloak->vfunction100(fn_inline_get(specs->m_3c4));
	}
	level = fn_inline_get(specs->m_5c8) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x47, 1);
		systems->vfunction55(0x47, 0x1a, (int *)info, 1);
	}
	level = fn_inline_get(specs->m_5b4) << 7;
	if (level > 0)
	{
		fn_inline_set(info[0], level, 0x41, 1);
		systems->vfunction55(0x41, 0x23, (int *)info, 1);
	}

	if ((char)loadModel)
		ship->fn_004156f9(specs->m_38);
	ship->fn_004199f4();
	ship->vfunction41((int)specs->m_138);
	ship->fn_00414d96();
	g_0084b47c->vfunction4();
	return (tObject_0042496f *)ship;
}
