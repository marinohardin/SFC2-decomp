// MATCH-ONLY: slot 73 with three arguments, see unsorted/tObject_0092deb4.h
#define tEntityShip_cpp
// Unit:      unsorted/tEntityShip.cpp
// Functions: 0x00414b8f to 0x00416e4f, 62 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#define tvectormath_all_members
#define tEntityShip_fn_00414bab_member
#include "unsorted/fn_00404b5e_ctype.h"
#include "unsorted/tNetMsg_kKillEntity.h"
#include <string.h>
#include <stdlib.h>
#include "unsorted/fn_00404230_open.h"
#include "Tiger/tstring.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_00918888.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tScrollText_Base.h"
#include "Tiger/tFormatStr.h"
#include "unsorted/tObject_004b0a39_entity.h"
#include "unsorted/fn_004232aa_List.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tESG2.h"
#include "unsorted/fn_00426141_Class.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/tControlMgr__tEntityControlCreator.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/tScienceOfficerSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_0041a7d6_use_facet.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/fn_0043bb8a_owner.h"
extern float g_008e0cd4[];
extern tString g_008e0d48;
extern tEntityMgr g_008e1060;
extern tEntity *g_008e1090[];
extern tCRandomSequence g_0090be68;





bool __stdcall fn_004274b8(tID aID, int aValue);

// HYPOTHESIS: tests whether an angle lies within a span around a centre, in 0x2000-step angle units.
// FUNCTION: STARFLEETOP 0x00414bab
bool tEntityShip::fn_00414bab(short aCenter, short aAngle, int aSpan)
{
	short lo = (aCenter - aSpan) & 0x1fff;
	short hi = (aCenter + aSpan) & 0x1fff;
	if (lo < hi)
	{
		if (lo <= aAngle && aAngle <= hi)
			return true;
	}
	else if ((lo <= aAngle && aAngle <= 0x2000) || (aAngle >= 0 && aAngle <= hi))
		return true;
	return false;
}

extern double g_00c7c148;
extern double g_00797040;
extern float g_00796ebc;

// HYPOTHESIS: the message's angle (short at +4) and flag (byte at +6) are read through a cast; the
// view of the message at 0x00414bfa is not declared yet. The result of slot 33's class is read
// through the entity itself.
// FUNCTION: STARFLEETOP 0x00414bfa
void tEntityShip::fn_00414bfa(tNetMsg *aMsg)
{
	double now = g_00c7c148;
	double last = field_ac0;
	if (now <= last + g_00797040 || fn_00414bab(*(short *)((char *)field_a18 + 4), *(short *)((char *)aMsg + 4), 0x16))
	{
		if (((vfunction33_result *)this)->fn_0041021f())
			return;
		if (fn_00414bab(*(short *)((char *)field_a18 + 4), *(short *)((char *)aMsg + 4), 0x72))
			return;
	}
	field_ac0 = now;
	gNetControl.mQueueMsg(aMsg, 0x18, fID, 0.0);
	field_a10 = 0x18;
	char *cur = (char *)field_a18;
	*(short *)(cur + 4) = *(short *)((char *)aMsg + 4);
	cur[6] = ((char *)aMsg)[6];
}

// HYPOTHESIS: the message is read as three dwords at +4, +8 and +0xc
// FUNCTION: STARFLEETOP 0x00414cad
void tEntityShip::fn_00414cad(tNetMsg *aMsg)
{
	gNetControl.mQueueMsg(aMsg, 0x19, fID, 0.0);
	field_a10 = 0x19;
	int *cur = (int *)field_a1c + 1;
	int *msg = (int *)aMsg + 1;
	cur[0] = msg[0];
	cur[1] = msg[1];
	cur[2] = msg[2];
}

// HYPOTHESIS: the message is read as one dword at +4
// FUNCTION: STARFLEETOP 0x00414cf5
void tEntityShip::fn_00414cf5(tNetMsg *aMsg)
{
	gNetControl.mQueueMsg(aMsg, 0x1a, fID, 0.0);
	field_a10 = 0x1a;
	*((int *)field_a20 + 1) = *((int *)aMsg + 1);
}

// HYPOTHESIS: the message is read as one dword at +4
// FUNCTION: STARFLEETOP 0x00414d2f
void tEntityShip::fn_00414d2f(tNetMsg *aMsg)
{
	gNetControl.mQueueMsg(aMsg, 0x16, fID, 0.0);
	field_a10 = 0x16;
	*((int *)field_a24 + 1) = *((int *)aMsg + 1);
}

// FUNCTION: STARFLEETOP 0x00414d69
int tEntityShip::fn_00414d69()
{
	return field_a94;
}

// FUNCTION: STARFLEETOP 0x00414d70
void tEntityShip::vfunction17()
{
	if (fField5C == 1)
		field_ad4->vfunction113(1.0f);
	tEntity::vfunction17();
}

// HYPOTHESIS: the systems at the indices 0x31 to 0x49 are weapons; the dword at +0xf8 is the type.
// FUNCTION: STARFLEETOP 0x00414d96
void tEntityShip::fn_00414d96()
{
	static char line[0x100];
	tString path = g_008e0d48;
	path += field_87d;
	std::ifstream in(path.mCharStr(), std::ios::in);
	if (in.good())
	{
		char group = -1;
		while (!in.eof())
		{
			in.getline(line, sizeof(line));
			if (line[0] == '<')
				group = atoi(line + 1);
			else if (line[0] == '>')
				group = -1;
			else if (group >= 0 && group < 10)
			{
				int index = atoi(line);
				((void **)field_a54[group])[index] = field_ad4->vfunction147(index + 0x31);
			}
		}
	}
	else
	{
		for (int i = 0; i < 25; i++)
		{
			tBaseWeapon *weapon = (tBaseWeapon *)field_ad4->vfunction147(i + 0x31);
			if (weapon)
			{
				((void **)field_a54[3])[i] = weapon;
				int type = *(int *)((char *)weapon + 0xf8);
				if ((type < 8 || type > 0xe) && type < 0x30)
					((void **)field_a54[2])[i] = weapon;
				else if (type >= 8 && type <= 0xe && type != 8)
					((void **)field_a54[1])[i] = weapon;
				else if (type >= 0x25 && type <= 0x2f)
					((void **)field_a54[4])[i] = weapon;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00414f41
int tEntityShip::fn_00414f41()
{
	if (field_ad4)
		return field_ad4->vfunction150();
	return 0;
}

// The archive helpers (unsorted/fn_0040D63F.cpp); 0x0040ecc4 takes its string as an int.
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);
void fn_0040ed22(tSFCStream &s, unsigned char flags);
void fn_0040ecfd(char *text, tSFCStream &s, unsigned char flags);
void fn_0040e9df(long *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eafc(unsigned char *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eb6e(tPoint3 *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040ec85(int size, void *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040ecc4(int n, tSFCStream &s, unsigned char flags, char *name);

// HYPOTHESIS: the object at 0xad4 is a tShipSystems (0x00448e4b returns one), whose slot 146
// returns the list of systems; both take the stream, 8 and the mode.
// FUNCTION: STARFLEETOP 0x00414f56
void tEntityShip::vfunction11(tSFCStream &s, int32u mode)
{
	unsigned char haveSystems;
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity ship:", s, mode);
	fn_0040e689(s);
	tPhysicalEntity::vfunction11(s, mode);
	fn_0040eb35(&field_8a0, s, mode, "fDesiredThrust");
	fn_0040eb35(&field_8a4, s, mode, "fCurrentThrust");
	fn_0040eb35(&field_8a8, s, mode, "fYawRate");
	fn_0040eb35(&field_8ac, s, mode, "fPitchRate");
	fn_0040eb35(&field_8b0, s, mode, "fRollRate");
	fn_0040eb35(&field_8b4, s, mode, "fAcclRate");
	fn_0040eb35(&field_8b8, s, mode, "fMaxSpeed");
	fn_0040eb35(&field_8bc, s, mode, "fBestSpeedYaw");
	fn_0040eb35(&field_8c0, s, mode, "fBestSpeed");
	fn_0040eb35(&field_8c4, s, mode, "fMaxSpeedYaw");
	fn_0040eb35(&field_8c8, s, mode, "fZeroSpeedYaw");
	fn_0040e9df((long *)&field_944, s, mode, "fSizeClass");
	fn_0040e9df((long *)&field_938, s, mode, "fFirstYearAvailable");
	fn_0040eb6e(&field_8e8, s, mode, "fCorrectionThrustersWork");
	fn_0040eb6e(&field_8f4, s, mode, "fCorrectionThrustersGoal");
	fn_0040eb6e(&field_900, s, mode, "fCorrentionThusters");
	fn_0040eb6e(&field_8e8, s, mode, "fCorrectionThrustersWork");
	fn_0040eb6e(&field_8cc, s, mode, "fOrientInertia");
	fn_0040eb6e(&field_8d8, s, mode, "fInertia");
	fn_0040eb6e(&field_90c, s, mode, "fFinalDest");
	fn_0040eb6e(&field_918, s, mode, "fZoneCenter");
	fn_0040eb35(&field_924, s, mode, "fDistanceFromZone");
	fn_0040eb35(&field_948[0], s, mode, "fCorrectionThrustersXWork");
	fn_0040eb35(&field_948[1], s, mode, "fCorrectionThrustersXGoal");
	fn_0040eb35(&field_948[2], s, mode, "fCorrectionThrustersYWork");
	fn_0040eb35(&field_948[3], s, mode, "fCorrectionThrustersYGoal");
	fn_0040eb35(&field_948[4], s, mode, "fCorrectionThrustersZWork");
	fn_0040eb35(&field_948[5], s, mode, "fCorrectionThrustersZGoal");
	fn_0040eb35(&field_948[6], s, mode, "fCorrectionThrustersX");
	fn_0040eb35(&field_948[7], s, mode, "fCorrectionThrustersY");
	fn_0040eb35(&field_948[8], s, mode, "fCorrectionThrustersZ");
	fn_0040eb35(&field_948[9], s, mode, "fEMDegreeCounterX");
	fn_0040eb35(&field_948[10], s, mode, "fEMDegreeCounterY");
	fn_0040eb35(&field_948[11], s, mode, "fEMDegreeCounterZ");
	fn_0040eb35(&field_a28[0], s, mode, "fDesiredPercentageX");
	fn_0040eb35(&field_a28[1], s, mode, "fDesiredPercentageY");
	fn_0040eb35(&field_a28[2], s, mode, "fDesiredPercentageZ");
	fn_0040eb35(&field_a34[0], s, mode, "fCurrentPercentageX");
	fn_0040eb35(&field_a34[1], s, mode, "fCurrentPercentageY");
	fn_0040eb35(&field_a34[2], s, mode, "fCurrentPercentageZ");
	fn_0040ec85(sizeof(field_92a), &field_92a, s, mode, "fERXInfluence");
	fn_0040ec85(sizeof(field_92c), &field_92c, s, mode, "fERYInfluence");
	fn_0040ec85(sizeof(field_92e), &field_92e, s, mode, "fERZInfluence");
	fn_0040ecc4((int)field_87d, s, mode, "fClassName");
	fn_0040ec85(sizeof(field_934), &field_934, s, mode, "fSpecialRole");
	fn_0040ec85(sizeof(field_86c), &field_86c, s, mode, "fRace");
	fn_0040ec85(sizeof(field_870), &field_870, s, mode, "fHullType");
	fn_0040ec85(sizeof(field_874), &field_874, s, mode, "fClassType");
	fn_0040ec85(sizeof(field_928), &field_928, s, mode, "fDir");
	fn_0040ec85(sizeof(field_878), &field_878, s, mode, "fIntelligenceLevel");
	fn_0040eb35(&field_8e4, s, mode, "fMass");
	fn_0040eafc((unsigned char *)&field_a0c, s, mode, "fShudder");
	if (mode & 2)
	{
		if (!field_ad4)
		{
			haveSystems = 0;
			fn_0040eafc(&haveSystems, s, mode, "DoWeHaveSystems");
		}
		else
		{
			haveSystems = 1;
			fn_0040eafc(&haveSystems, s, mode, "DoWeHaveSystems");
			((tShipSystems *)field_ad4)->vfunction11((int)&s, 8, mode);
			((tShipSystems *)field_ad4)->vfunction147()->vfunction25((int)&s, 8, mode);
		}
	}
	else
	{
		fn_0040eafc(&haveSystems, s, mode, "DoWeHaveSystems");
		if (haveSystems == 1)
		{
			((tShipSystems *)field_ad4)->vfunction11((int)&s, 8, mode);
			tIndividualShipSystemList *systems = ((tShipSystems *)field_ad4)->vfunction147();
			if (systems)
				systems->vfunction25((int)&s, 8, mode);
		}
	}
	fn_0040e691(s);
}

// HYPOTHESIS: a range of angles. The three arguments are compared as signed words,
// and the callers pop them (0x00417261 and 0x00421e8a).
// FUNCTION: STARFLEETOP 0x00415450
int fn_00415450(short first, short last, short angle)
{
	if (first > last)
		last += 0x2000;
	if (first <= angle && last >= angle)
		return 1;
	return 0;
}

// HYPOTHESIS: returns the entity's position, or the AI captain's helm target while the flag at
// 0x5c is set.
// FUNCTION: STARFLEETOP 0x00415479
tPoint3 tEntityShip::fn_00415479()
{
	if (fField5C)
	{
		tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235a7(fID);
		// HYPOTHESIS: the original's 0x0051e3a1 returns a pointer to the point; the header declares void.
		tPoint3 *(tAICaptain::*getPoint)() = (tPoint3 *(tAICaptain::*)())&tAICaptain::fn_0051e3a1;
		tPoint3 *point = (captain->*getPoint)();
		if (point)
			return *point;
		return captain->fn_0051e37d();
	}
	else
	{
		tEntity *target = (fTargetID < 0 || fTargetID >= 0x4000) ? 0 : g_008e1090[fTargetID];
		if (target)
			return target->fCurrPos;
		tPoint3 other;
		char flag;
		fn_0041553a(&other, &flag);
		if (flag)
			return other;
		return fCurrPos;
	}
}

// HYPOTHESIS: slot 23 of the object at +0x14 fills the point; without the object the flag is
// cleared and the point is zero. aPoint is returned.
// MATCH-ONLY: the call goes through the vtable by hand until the class of fField14 is declared.
// FUNCTION: STARFLEETOP 0x0041553a
tPoint3 *tEntityShip::fn_0041553a(tPoint3 *aPoint, char *aFlag)
{
	if (fField14)
	{
		typedef void (tEntityShip::*tSlot23)(tPoint3 *, char *);
		(((tEntityShip *)fField14)->*(*(tSlot23 *)(*(void ***)fField14 + 0x5c / 4)))(aPoint, aFlag);
		return aPoint;
	}
	*aFlag = 0;
	aPoint->mSet(0.0f, 0.0f, 0.0f);
	return aPoint;
}

// HYPOTHESIS: the heading relative to the first node of the list at +0x50 of the object at +0x14:
// state 1 holds a point, any other an angle. Without a node, slot 66 answers.
// FUNCTION: STARFLEETOP 0x0041556f
short tObject_004b0a39_entity::fn_0041556f()
{
	// HYPOTHESIS: the object at +0x14 holds the list at +0x50.
	struct tHolder { char field_0x0[0x50]; fn_004232aa_List list; };
	tHolder *holder = (tHolder *)fField14;
	int *node = holder->list.fn_00423402();
	if (node)
	{
		if (*node == 1)
			return field_0x90 - g_008e1060.mDirectionToPoint(this, *(tPoint3 *)(node + 2));
		return *(short *)(node + 5);
	}
	return vfunction66(0);
}

// HYPOTHESIS: the object at +0x14 has no declared class with this slot; slot 18 takes the point by value.
// MATCH-ONLY: the call goes through the vtable by hand until the class of fField14 is declared.
// FUNCTION: STARFLEETOP 0x004155c1
void tEntityShip::fn_004155c1(tPoint3 *aPoint)
{
	if (fField14)
	{
		typedef void (tEntityShip::*tSlot18)(tPoint3);
		(((tEntityShip *)fField14)->*(*(tSlot18 *)(*(void ***)fField14 + 0x48 / 4)))(*aPoint);
	}
}

// HYPOTHESIS: slot 22 of the object at +0x14 returns a 16-bit angle; the result relative to
// the angle at 0x90 is folded into -0x1000..0x1000.
// MATCH-ONLY: the call goes through the vtable by hand until the class of fField14 is declared.
// FUNCTION: STARFLEETOP 0x004155ed
short tEntityShip::vfunction66(char param_1)
{
	typedef short (tEntityShip::*tSlot22)();
	if (fField14)
	{
		if (param_1)
		{
			short angle = ((((tEntityShip *)fField14)->*(*(tSlot22 *)(*(void ***)fField14 + 0x58 / 4)))() - field_0x90) & 0x1fff;
			if (angle > 0x1000)
				angle -= 0x2000;
			return angle;
		}
		return (((tEntityShip *)fField14)->*(*(tSlot22 *)(*(void ***)fField14 + 0x58 / 4)))();
	}
	return 0;
}

// HYPOTHESIS: forwards two arguments to slot 17 of the object at +0x14.
// FUNCTION: STARFLEETOP 0x00415628
void tEntityShip::fn_00415628(short param_1, int param_2)
{
	if (fField14)
	{
		typedef void (tEntityShip::*tSlot17)(short, int);
		(((tEntityShip *)fField14)->*(*(tSlot17 *)(*(void ***)fField14 + 0x44 / 4)))(param_1, param_2);
	}
}

// HYPOTHESIS: forwards one argument to slot 21 of the object at +0x14.
// FUNCTION: STARFLEETOP 0x0041563f
void tEntityShip::fn_0041563f(int param_1)
{
	if (fField14)
	{
		typedef void (tEntityShip::*tSlot21)(int);
		(((tEntityShip *)fField14)->*(*(tSlot21 *)(*(void ***)fField14 + 0x54 / 4)))(param_1);
	}
}

// HYPOTHESIS: forwards one argument to slot 20 of the object at +0x14, then calls 0x00419e4a with 0x1f.
// FUNCTION: STARFLEETOP 0x00415652
void tEntityShip::fn_00415652(int param_1)
{
	if (fField14)
	{
		typedef void (tEntityShip::*tSlot20)(int);
		(((tEntityShip *)fField14)->*(*(tSlot20 *)(*(void ***)fField14 + 0x50 / 4)))(param_1);
		fn_00419e4a(0x1f);
	}
}

// HYPOTHESIS: slot 93 of the object at 0xad4 returns an object whose slot 97 takes one argument
// and returns a count; the result is graded by the state at 0x878.
// MATCH-ONLY: the second call goes through the vtable by hand until that object's class is declared.
// FUNCTION: STARFLEETOP 0x00415672
int tEntityShip::fn_00415672(int param_1)
{
	if (field_ad4)
	{
		void *obj = field_ad4->vfunction93();
		if (obj)
		{
			typedef int (tEntityShip::*tSlot97)(int);
			int count = (((tEntityShip *)obj)->*(*(tSlot97 *)(*(void ***)obj + 0x184 / 4)))(param_1);
			if (field_878 <= 11)
			{
				if (field_878 <= 4)
					return count;
				if (count > 0)
					return 4;
			}
		}
	}
	return 0;
}

// HYPOTHESIS: same chain as fn_00415672, returning slot 97's result ungraded.
// MATCH-ONLY: the second call goes through the vtable by hand until that object's class is declared.
// FUNCTION: STARFLEETOP 0x004156b8
int tEntityShip::fn_004156b8(int param_1)
{
	if (field_ad4)
	{
		void *obj = field_ad4->vfunction93();
		if (obj)
		{
			typedef int (tEntityShip::*tSlot97)(int);
			return (((tEntityShip *)obj)->*(*(tSlot97 *)(*(void ***)obj + 0x184 / 4)))(param_1);
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004156e3
fn_004288d1_Object *tEntityShip::fn_004156e3()
{
	field_a44->fn_004288d1();
	return field_a44;
}

extern tControlMgr g_008e07cc;
extern char g_0083cbb8[];
void * __stdcall fn_0040fda6(void *a, char *name);
tObject_00413a8d_arg *fn_0042f39a(const char *aName);
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x004156f9
void tEntityShip::fn_004156f9(const char *aName)
{
	static tObject_0040ce21 marker("It's alive... Well Kinda");

	// MATCH-ONLY: 0x0040fda6 is claimed as a free function; the original calls it as a member of the
	// object at 0x008e07cc.
	typedef void *(tControlMgr::*tCreate)(void *, char *);
	union { void *(__stdcall *function)(void *, char *); tCreate member; } create;
	create.function = fn_0040fda6;
	fField14 = (tObject_0040ffc9_owned *)(g_008e07cc.*create.member)(this, g_0083cbb8);
	if (aName)
	{
		fn_00413a8d(fn_0042f39a(aName));
		char *name = new char[strlen(aName) + strlen("_BRK.mod") + 1];
		strcpy(name, aName);
		char *extension = strrchr(name, '.');
		if (extension)
		{
			strcpy(extension, "_BRK.mod");
			// HYPOTHESIS: 0x0053f2d6 is a folded setter of the dword at 0x8c.
			((fn_0053f25c_owner *)this)->fn_0053f2d6((long)fn_0042f39a(name));
		}
		delete[] name;
	}
	field_1bc = (tObject_00426563_1bc *)new fn_00426141_Class((fn_00426141_Game *)this);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004157ed _$E17

// HYPOTHESIS: asks every system of type 0x15 among indices 0x31 to 0x49 (slot 12 gives the type)
// through its slot 156; stops with 0 at the first that answers 0.
// MATCH-ONLY: the system's calls go through the vtable by hand until its class is declared.
// FUNCTION: STARFLEETOP 0x004157ee
int tEntityShip::fn_004157ee(int param_1, int param_2, int param_3)
{
	for (int i = 0; i < 25; i++)
	{
		void *sys = field_ad4->vfunction147(i + 0x31);
		if (sys)
		{
			typedef int (tEntityShip::*tSlot12)();
			typedef int (tEntityShip::*tSlot156)(int, int, int);
			if ((((tEntityShip *)sys)->*(*(tSlot12 *)(*(void ***)sys + 0x30 / 4)))() == 0x15)
			{
				param_1 = (((tEntityShip *)sys)->*(*(tSlot156 *)(*(void ***)sys + 0x270 / 4)))(param_1, param_2, param_3);
				if (param_1 == 0)
					return 0;
			}
		}
	}
	return param_1;
}

// FUNCTION: STARFLEETOP 0x0041584e
bool tEntityShip::fn_0041584e(int *aLargest)
{
	int total = 0;
	for (int i = 0; i < 25; i++)
	{
		void *sys = field_ad4->vfunction147(i + 0x31);
		if (sys)
		{
			typedef int (tEntityShip::*tSlot12)();
			typedef int (tEntityShip::*tSlot155)();
			if ((((tEntityShip *)sys)->*(*(tSlot12 *)(*(void ***)sys + 0x30 / 4)))() == 0x15)
			{
				total += (((tEntityShip *)sys)->*(*(tSlot155 *)(*(void ***)sys + 0x26c / 4)))();
				int charge = ((tESG2 *)sys)->fn_004dc9df();
				if (total > 0 && aLargest && charge != -1 && charge > *aLargest)
					*aLargest = charge;
			}
		}
	}
	return total > 0;
}

// FUNCTION: STARFLEETOP 0x00414b8f
// FUNCTION: STARFLEETOP 0x004158c1
tEntityShip::~tEntityShip()
{
	tString path = g_008e0d48;
	path += field_87d;
	std::ofstream file(path.mCharStr(), std::ios::out | std::ios::trunc);
	if (file.good())
	{
		for (long i = 0; i < 10; i++)
		{
			file << '<' << i << std::endl;
			if (field_a54[i])
			{
				for (int j = 0; j < 25; j++)
				{
					if (((int *)field_a54[i])[j])
						file << j << std::endl;
				}
			}
			file << '>' << std::endl;
		}
	}
	if (field_1bc)
	{
		delete field_1bc;
		field_1bc = 0;
	}
	if (field_ad4)
		field_ad4 = field_ad4->vfunction0();
	if (field_a44)
	{
		delete field_a44;
		field_a44 = 0;
	}
	for (int k = 0; k < 10; k++)
	{
		if (field_a54[k])
			delete field_a54[k];
	}
	if (field_a18)
		delete field_a18;
	if (field_a1c)
		delete field_a1c;
	if (field_a20)
		delete field_a20;
	if (field_a24)
		delete field_a24;
}

// The library's `vbase destructor' of std::ofstream; the local file in ~tEntityShip emits it.
// FUNCTION: STARFLEETOP 0x00415ad9 ??_D?$basic_ofstream@DU?$char_traits@D@std@@@std@@QAEXXZ

// FUNCTION: STARFLEETOP 0x00415aed
bool tEntityShip::fn_00415aed(tEntityShip *aOther)
{
	float theirs = aOther->vfunction14() / (aOther->vfunction63() + 1e-5);
	float mine = vfunction14() / (vfunction63() + 1e-5);
	if (aOther && theirs >= mine)
	{
		if (aOther->vfunction14() != fRadius || aOther->fID >= fID)
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00415b6b
float tEntityShip::vfunction63()
{
	if (field_a40 == 7 || field_a40 == 8)
		return 0.0f;
	return field_8a4 / vfunction55();
}

extern char g_b0083c766;    // "shipstacking"
// HYPOTHESIS: the speed a ship changes its height with, the clearance added to another ship's
// height, and the greatest height.
extern float g_00796eb8;
extern float g_00796eb4;
extern float g_00796ec0;
extern void (*g_p008ac574)(float, float *);

// HYPOTHESIS: ship stacking: a ship that stands still sinks back to height 0; a moving one rises
// over each ship 0x00415aed ranks before it that comes too near on the path between the two.
// FUNCTION: STARFLEETOP 0x00415b96
void tEntityShip::fn_00415b96()
{
	if (g_b0083c766)
	{
		double now = g_0090bef0;
		float elapsed = now - field_930;
		if (vfunction63() == 0.0f)
		{
			tPoint3 offset = fn_004130d0();
			if (offset.z > 0.0f)
			{
				offset.z -= g_00796eb8 * elapsed;
				if (offset.z < 0.0f)
					offset.z = 0.0f;
			}
			fn_00413112(offset);
			return;
		}

		float height = fn_004130d0().z;
		float speed = 0.0f;
		if (height > 0.0f)
			speed = -g_00796eb8;
		else if (height < 0.0f)
			speed = g_00796eb8;

		for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
		{
			tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
			if (ship && ship->fID != fID && ship != this && fn_00415aed(ship))
			{
				tObject_00528a11 selector(fID, 0, 4, ship->fID, 1);
				float time;
				float distance;
				gObject_0096eca8.fn_005294aa(time, distance, selector);

				tPoint3 mine = fCurrPos;
				tPoint3 theirs = ship->fCurrPos;
				float dx = mine.x - theirs.x;
				float dy = mine.y - theirs.y;
				float range;
				g_p008ac574(dx * dx + dy * dy, &range);
				if (distance < range)
					range = distance;
				else
					time = 1.0f;
				if (time < 1.0f)
					time = 1.0f;

				float theirHeight = ship->fn_004130d0().z;
				float myHeight = fn_004130d0().z;
				float reach = (ship->vfunction14() + fRadius) * 2.0f;
				if (range < reach)
				{
					float gap = ship->field_0x88->vfunction25() - field_0x88->vfunction26();
					if (gap >= g_00796ebc)
						gap = 0.0f;
					else if (gap > 0.0f)
						gap += g_00796eb4;
					if (myHeight - theirHeight < gap)
					{
						float needed = (gap + theirHeight - height) / time;
						if (speed < needed)
							speed = needed;
					}
				}
			}
		}

		tPoint3 offset = fn_004130d0();
		float z = speed * elapsed + offset.z;
		if (z >= 0.0f)
		{
			offset.z = z;
			if (z > g_00796ec0)
				fn_00413112(tPoint3(offset.x, offset.y, g_00796ec0));
			else
				fn_00413112(offset);
		}
		else
			fn_00413112(tPoint3(offset.x, offset.y, 0.0f));
	}
}

short ArcTangent(float x, float y);
long fn_004a6cd1(void *aShip);

// FUNCTION: STARFLEETOP 0x00415e63
void tEntityShip::vfunction3()
{
	tPhysicalEntity::vfunction3();
	if (g_008e1060.mGetPlayersControledEntity() == this && fField5C == 1)
		vfunction17();
	if (field_0x88)
		field_0x88->vfunction5();
	if (field_1bc)
		((fn_00426141_Class *)field_1bc)->fn_0042630b();
	if (field_af0)
		fn_0041a0d4();
	fn_00415b96();
	double time = g_0090bef0;
	field_b0c = field_b0c - (time - field_930);
	time = g_0090bef0;
	field_930 = time;
	vfunction48();
	fn_0041687b();
	tObject_00416d41_ad4 *&systems = field_ad4;
	systems->vfunction51();
	systems->vfunction49();
	systems->vfunction13();
	field_878 = fn_004a6cd1(this);
	double now = g_0090bef0;
	if (now - field_978 >= 0.05f)
	{
		field_978 = now;
		field_a44->fn_00428b63();
	}

	tEntity *target = g_008e1060.mFindID(fTargetID);
	if (!target || !(target->fProperties & 2) || !(fProperties & 0x10))
	{
		fTargetID = -1;
		((tObject_0042496f *)this)->fn_004168ff(-1);
	}

	// HYPOTHESIS: 0x16 is the kind of tEntity_Astral_Sun.
	tEntity *sun = g_008e1060.fn_0055f269();
	while (true)
	{
		if (!sun)
			break;
		if (sun->vfunction18() == 0x16)
			break;
		sun = sun->fPrev;
	}
	if (sun && (fClassification & 8))
	{
		tPoint3 mine = fCurrPos;
		tPoint3 theirs = sun->fCurrPos;
		field_0x90 = ArcTangent(theirs.x - mine.x, theirs.y - mine.y) - 0x800;
	}
}

// HYPOTHESIS: a grade for the entity given, 0xd meaning none; while the ship's ID is switched to
// the entity's, the sensor group's answer for 0 is added, capped at 0xc.
// FUNCTION: STARFLEETOP 0x00415ff4
int tEntityShip::vfunction71(tEntity *aEntity)
{
	tID id = vfunction12();
	int result = 0;
	tEntity *entity = g_008e1060.fn_004249c0(aEntity);
	if (entity)
	{
		result = ((tEntityShip *)entity)->vfunction70();
		if (result != 0xd)
		{
			vfunction13(aEntity->fID);
			tSensorGroupSystem *sensors = field_ad4->vfunction84();
			if (sensors)
			{
				result += sensors->fn_0043eca6(0);
				if (result > 0xc)
					result = 0xc;
			}
			vfunction13(id);
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00416067
void tEntityShip::vfunction13(tID aID)
{
	fTargetID = aID;
	if (fn_00416085())
		fn_004160c2();
}

// FUNCTION: STARFLEETOP 0x00416085
bool tEntityShip::fn_00416085()
{
	bool found = false;
	fn_00416085_Object *ids = field_ad4->vfunction88();
	if (ids)
	{
		for (int i = 0; i < 4; i++)
		{
			if (ids->vfunction116(i) == fTargetID)
				found = true;
		}
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x004160c2
void tEntityShip::fn_004160c2()
{
	fn_00416085_Object *ids = field_ad4->vfunction88();
	if (ids)
	{
		// HYPOTHESIS: the same slot 116 as in 0x00416085, its result unused here
		for (int i = 0; i < 4; i++)
			ids->vfunction116(i);
	}
}

// FUNCTION: STARFLEETOP 0x004160ee
bool tEntityShip::vfunction68()
{
	tObject_00413a8d_arg *&object = field_0x88;
	if (object->vfunction25() - object->vfunction26() > g_00796ebc && field_870 != 4 && field_870 != 5)
		return false;
	return true;
}

// HYPOTHESIS: the view's matrix (slot 55) gives the viewer's position; a point more than 250
// away from it is brought back to that distance.
// FUNCTION: STARFLEETOP 0x0041613e
tPoint3 fn_0041613e(tObject_00413ac3_arg *aView, const tPoint3 &aPoint)
{
	tPoint3 origin(0.0f, 0.0f, 0.0f);
	aView->vfunction55()->mInverseTransform(origin);
	tPoint3 delta = aPoint - origin;
	float length = delta.mLength();
	if (length < 250.0f)
		return aPoint;
	delta /= length;
	return origin + delta * 250.0f;
}

// FUNCTION: STARFLEETOP 0x004161da
void tEntityShip::vfunction67(tObject_00413ac3_arg *aView)
{
	if (vfunction68())
	{
		tPoint3 point = fn_0041613e(aView, fCurrPos);
		tMatrix matrix;
		matrix.mIdentity();
		matrix.mForceTranslate(point.x, point.y, point.z);
		matrix.mRotX(kAngle90);
		matrix.mRotY(field_0x90);
		matrix.mRotZ(field_0x94);
		matrix.mRotX(field_0x92);
		matrix.mRotZ(field_92e);
		matrix.mRotX(field_92a);
		matrix.mMult(field_980);
		aView->vfunction57(&matrix);
	}
}

// FUNCTION: STARFLEETOP 0x004162b9
void tEntityShip::vfunction4(tObject_00413ac3_arg *aObject)
{
	static tObject_0040ce21 marker("Look at the Pretty colors");

	if (field_0x88 && (fProperties & 1) && field_878 < 0xd)
	{
		tMatrix *matrix = vfunction28(false);
		aObject->vfunction57(matrix);
		if (gObject_00918888->vfunction8() == 5)
			vfunction67(aObject);

		float a = field_ad4->vfunction34()->field_18;
		float b = field_ad4->vfunction34()->field_20;
		float c = field_ad4->vfunction34()->field_1c;
		tObject_00416d41_bounds *bounds = field_ad4->vfunction34();
		float d = bounds->field_20;
		float ratio = (a - b) / (c - d);

		if (vfunction32())
		{
			int state = field_870;
			if (state >= 0x18)
				field_0x88->vfunction7(aObject, vfunction74(), 0.0f, 0);
			else if (state > 0xd && state <= 0x12)
				field_0x88->vfunction7(aObject, vfunction74(), 1.0f - ratio, 2);
			else if (state == 6)
				field_0x88->vfunction7(aObject, vfunction74(), 1.0f - ratio, 1);
			else
				field_0x88->vfunction7(aObject, vfunction74(), 1.0f - ratio, 0);
		}
		else if (fn_00419c87())
		{
			tObject_00416d41_list *list = field_ad4->vfunction86();
			int count = 0;
			if (list != 0)
				count = list->vfunction9();

			int i = 0;
			float *p = g_008e0cd4;
			while (i < count || p == g_008e0cd4)
			{
				tMatrix m = *vfunction28(false);
				m.mPostTranslate(p[-1], p[0], p[1]);
				aObject->vfunction57(&m);
				field_0x88->vfunction6(aObject, 0.0f, 0);
				i++;
				p += 3;
			}
		}
		else
		{
			int state = field_870;
			if (state >= 0x18)
				field_0x88->vfunction6(aObject, 0.0f, 0);
			else if (state > 0xd && state <= 0x12)
				field_0x88->vfunction6(aObject, 1.0f - ratio, 2);
			else if (state == 6)
				field_0x88->vfunction6(aObject, 1.0f - ratio, 1);
			else
				field_0x88->vfunction6(aObject, 1.0f - ratio, 0);
		}
	}

	fn_004103e2(aObject);

	if (field_1bc)
	{
		tMatrix *matrix = vfunction28(false);
		if (memcmp(matrix, aObject->vfunction58(), sizeof(tMatrix)) != 0)
			aObject->vfunction57(matrix);
		((fn_00426141_Class *)field_1bc)->fn_00426563((tView3D *)aObject);
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004165b6 _$E19

// FUNCTION: STARFLEETOP 0x004165b7
void tEntityShip::fn_004165b7()
{
	field_add = false;
	fProperties &= ~3;
	vfunction17();
	field_8b8 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004165d4
void tEntityShip::fn_004165d4()
{
	field_add = false;
	tEntityShip::vfunction5();
}

extern tScrollText_Base *g_0096908c;
extern const char g_00796e90[];
void fn_0041455b(int a, int b);

// HYPOTHESIS: the ship dies: tells the other players, reports the loss of a ship of the player's
// team and leaves a placeholder entity with the ship's object at 0x8c.
// FUNCTION: STARFLEETOP 0x004165e0
void tEntityShip::vfunction5()
{
	if (!fIsAlive)
	{
		static tObject_0040ce21 marker("He's Dead Jim");
		return;
	}

	fIsAlive = false;
	if (g_008e1060.fn_004235fa(fID))
	{
		if (field_a8c)
			return;

		tNetMsg_kKillEntity msg;
		msg.field_0x4 = field_add;
		gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);

		if (!fn_00419c87() && field_add == true)
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if (player && fTeam == player->fTeam)
			{
				tFormatStr text;
				text.mTag("Name", vfunction42());
				g_0096908c->vfunction4(&text, "Destroyed", (long)g_00796e90, -1.0f);
			}
			fn_0041677d();
		}
	}

	if (!field_a8c)
	{
		fn_004102d9(1, 0, 0, 0, 0);
		tObject_00416d41_list *list = field_ad4->vfunction86();
		if (list)
			list->vfunction54(0);
		if (!fn_00419c87() && field_add == true)
		{
			fn_0041455b((int)this, (int)field_0x8c);
			field_0x8c = 0;
		}
		gObject_0090be60->fn_004276bf(fTeam, field_1c0.m_5dc, 0);
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0041677c _$E21

// HYPOTHESIS: the explosion of a dying ship: it damages every other entity in range that can be
// hit. The amount is the science officer's value at 0xb8; under 10 it halves the range.
// FUNCTION: STARFLEETOP 0x0041677d
void tEntityShip::fn_0041677d()
{
	int amount = 0;
	float range = 1.999f;
	tScienceOfficerSystem *officer = field_ad4->vfunction82();
	if (officer)
	{
		amount = officer->fn_0043c798();
		if (amount < 10)
			range = 0.999f;
	}

	std::vector<tPhysicalEntity *> *list = gObject_008f5170.fn_004255b5(fCurrPos, range * 10.0f + vfunction14());
	for (std::vector<tPhysicalEntity *>::iterator i = list->begin(); i != list->end(); i++)
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24(*i);
		if (entity && entity != this && (entity->fProperties & 2))
		{
			unsigned seed = ((g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet()) & 0x7fffffff;
			tID id = fID;
			entity->vfunction27(id, g_008e1060.fn_004245e1(entity, this), amount, seed, 0xb);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0041687b
void tEntityShip::fn_0041687b()
{
	field_8a0 = field_ad4->vfunction28()->field_18 * 10.0;
}

// FUNCTION: STARFLEETOP 0x0041689a
// HYPOTHESIS: the table at 0xa98 holds seven doubles; the bound reaches past field_a98[5].
double tEntityShip::fn_0041689a(int param_1)
{
	if (param_1 < 7)
		return field_a98[param_1];
	return 0.0;
}

// FUNCTION: STARFLEETOP 0x004168b5
void tEntityShip::fn_004168b5(double param_1, int param_2)
{
	if (param_2 < 7)
		field_a98[param_2] = param_1;
}

// FUNCTION: STARFLEETOP 0x004168cc
void tEntityShip::fn_004168cc(int param_1, int param_2)
{
	field_ad4->vfunction18(param_1, param_2);
}

// FUNCTION: STARFLEETOP 0x004168e2
unsigned char tEntityShip::fn_004168e2(int param_1)
{
	return field_ad4->vfunction20(param_1);
}

// FUNCTION: STARFLEETOP 0x004168f4
void tEntityShip::fn_004168f4()
{
	field_b0c = 0.4f;
}

// HYPOTHESIS: sets the target, if bit 4 of the properties is set, and tells the ship's systems
// and communications officer. Callers reach the ship as a tObject_0042496f.
// FUNCTION: STARFLEETOP 0x004168ff
void tObject_0042496f::fn_004168ff(int param_1)
{
	tEntityShip *ship = (tEntityShip *)this;
	if (ship->fProperties & 0x10)
	{
		ship->field_ad4->vfunction19(param_1);
		ship->fTargetID = param_1;
		if (param_1 != -1)
		{
			tCommunicationsOfficerSystem *officer = ship->field_ad4->vfunction80();
			if (officer)
				officer->fn_0043afb6(param_1);
		}
	}
}

// HYPOTHESIS: hands every other ship of this ship's team to the player when this ship is the one the
// player controls, then removes this ship.
// MATCH-ONLY: 0x00525081 is declared on tObject_008e1060 only; tEntityMgr has no declaration of it
// yet (HEADER REQUEST), so the call goes through a member pointer on the entity manager.
// FUNCTION: STARFLEETOP 0x00416944
void tEntityShip::vfunction69(bool param_1)
{
	int (tEntityMgr::*getPlayerID)() = (int (tEntityMgr::*)())&tObject_008e1060::fn_00525081;
	tID myID = fID;
	if ((g_008e1060.*getPlayerID)() == myID)
	{
		std::vector<int> *ships = gObject_0090be60->fn_00426f1a(fTeam);
		for (std::vector<int>::iterator it = ships->begin(); it != ships->end(); it++)
		{
			int id = *it;
			tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(id);
			if (ship && ship->field_874 != 1)
			{
				fn_00437d8d_Object *system = ship->field_ad4->vfunction83();
				if ((!system || !system->fn_00437d8d()) && g_008e1060.fn_004235fa(id) && ship != this && !ship->fn_00419c87())
					g_008e1060.mMarkIDasControledByPlayer(id);
			}
		}
	}
	if (!param_1)
		vfunction5();
	else
		fn_004165d4();
}

// FUNCTION: STARFLEETOP 0x00416a0e
void tEntityShip::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
	if (field_ad4 == 0)
		return;
	if (field_870 == 0xf)
		return;

	g_008e1060.fn_004235cd(a3, a5);

	int kind = a4;
	if ((kind == 8 || kind == 10 || kind == 0xb) && vfunction32())
	{
		tCloakSystem *cloak = field_ad4->vfunction95();
		if (cloak)
			cloak->fn_00438390();
	}

	int hit = field_ad4->vfunction144(a1, a2, a3, kind, a5);
	if (kind == 6 || kind == 7)
	{
		if (field_ad4->vfunction16())
			vfunction69(0);
		return;
	}

	gObject_0090be60->fn_004276bf(fTeam, field_ad4->vfunction154(), 2);
	gObject_0090be60->fn_004276bf(fTeam, field_ad4->vfunction155(), 1);
	// MATCH-ONLY: the original pushes the whole dword of a1; 0x00426886 is claimed with an unsigned int.
	if (hit && field_1bc)
		((fn_00426141_Class *)field_1bc)->fn_00426886(*(unsigned int *)&a1);

	if (field_ad4->vfunction16())
	{
		vfunction69(0);
		if (gObject_0092deb4->vfunction7() != 0 && gObject_0092deb4->vfunction7() != 1)
			return;
		// MATCH-ONLY: 0x004274b8 is claimed as a free function; the original calls it as a member of
		// the object at 0x0090be60.
		union { bool (__stdcall *function)(tID, int); bool (tObject_0090be60::*member)(tID, int); } sameTeam;
		sameTeam.function = fn_004274b8;
		if (!(gObject_0090be60->*sameTeam.member)(a5, ((tObject_00525081 *)&g_008e1060)->fn_00525081()))
			return;
		gObject_0092deb4->vfunction73(0, gObject_0096ed60.fn_0052ca48(field_87d), 1);
		return;
	}

	int arg;
	if (kind == 9)
		arg = 1;
	else if (kind == 10)
		arg = 2;
	else
		arg = 0;
	fn_004102d9(0x80, a5, arg, 0, 0);
	if (!field_ad4->vfunction16())
		fn_00419e84(a5);
}

// FUNCTION: STARFLEETOP 0x00416bea
void tEntityShip::fn_00416bea(float param_1)
{
	field_ad4->vfunction22(param_1);
}

// FUNCTION: STARFLEETOP 0x00416c02
int tEntityShip::vfunction23()
{
	if (field_ad4)
		return field_ad4->vfunction141();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00416c17
float tEntityShip::vfunction24()
{
	if (field_ad4)
	{
		tObject_00416d41_bounds *bounds = field_ad4->vfunction34();
		if (bounds)
		{
			float value = bounds->field_18;
			if (value > 1.0f)
				return 1.0f;
			if (value >= 0.0f)
				return value;
		}
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00416c58
void tEntityShip::fn_00416c58(tPoint3 &aVelocity, float aScale)
{
	tPoint3 delta(0.0f, 0.0f, 0.0f);
	tPoint3 direction(aVelocity);
	direction.mNormalize();
	delta.x = direction.x * (aScale * -2500.5f);
	delta.y = direction.y * (aScale * -2500.5f);
	delta.z = direction.z * (aScale * -2500.5f);
	aVelocity += delta;
	if ((aVelocity.x < 0.0f && delta.x < 0.0f) || (aVelocity.x > 0.0f && delta.x > 0.0f))
		aVelocity.x = 0.0f;
	if ((aVelocity.y < 0.0f && delta.y < 0.0f) || (aVelocity.y > 0.0f && delta.y > 0.0f))
		aVelocity.y = 0.0f;
	if ((aVelocity.z < 0.0f && delta.z < 0.0f) || (aVelocity.z > 0.0f && delta.z > 0.0f))
		aVelocity.z = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00416d41
bool tEntityShip::vfunction31()
{
	if (field_870 == 24 || field_870 == 26 || field_870 == 12 || field_870 == 11
		|| field_870 == 8 || field_870 == 7 || field_870 == 6 || field_870 == 10)
		return false;
	return true;
}

// FUNCTION: STARFLEETOP 0x00416d75
bool tEntityShip::vfunction32()
{
	tCloakSystem *cloak = field_ad4->vfunction95();
	if (cloak)
	{
		// HYPOTHESIS: the original calls vftable offset 0x194 (slot 101); tCloakSystem.h's
		// float-taking vfunction39/40 hide the base slots, so this call builds at 0x198.
		bool flag;
		return cloak->vfunction102(&flag) ? true : false;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00416da2
void *tEntityShip::vfunction33()
{
	if (field_ad4)
		return field_ad4->vfunction95();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00416db7
float tEntityShip::vfunction74()
{
	tCloakSystem *cloak = (tCloakSystem *)vfunction33();
	if (!cloak)
		return 1.0f;
	// HYPOTHESIS: the original calls vftable offset 0x194 (slot 101), as 0x00416d75 does.
	bool flag;
	int level = cloak->vfunction102(&flag);
	if (flag)
		return 1.0f;
	switch (level)
	{
	case 0:
		return 1.0f;
	case 1:
	case 7:
		return 0.85f;
	case 2:
	case 8:
		return 0.7f;
	case 3:
	case 9:
		return 0.55f;
	case 4:
	case 10:
		return 0.4f;
	case 5:
	case 11:
		return 0.25f;
	default:
		return 0.2f;
	}
}

#include "unsorted/tEntityControlShip.h"

// Empty lines keep the line numbers.













// HYPOTHESIS: a free ship's movement in the time given: the speed moves towards the one asked for, the
// three angles turn by their rates (stopping at the helm's angles), and the way is along the heading,
// with the pushes at 0x8d8 and 0x8e8 added.
// MATCH-ONLY: the double casts keep VC6 from folding or reordering the products.
// HYPOTHESIS: not exact, for one reason: the original passes four floats (0, 0, 0 and the time) to
// 0x004177c8, an empty body that is claimed with four ints. With float parameters there, and
// (0.0f, 0.0f, 0.0f, param_2) in the call below, every byte of this function matches.
// FUNCTION: STARFLEETOP 0x00416e4f
void tEntityShip::vfunction73(tPoint3 *param_1, float param_2)
{
	tPoint3 move(0.0f, 0.0f, 0.0f);
	float turnRate = vfunction65();
	float pitchRate = (float)(double)fn_inline_8b0();
	float rollRate = (float)(double)fn_inline_8ac();
	float factor = vfunction55();
	if (factor == 0.0f)
		factor = 1.0f;
	float maxSpeed = (double)fn_inline_8a0() * (field_a8c * 100 + 1);
	float speed = field_8a4;
	tHelmOfficerSystem *helm = field_ad4->vfunction79();
	float step;
	if (helm)
	{
		float rate = ((fn_0043bb8a_owner *)helm)->fn_0043bb8a();
		float scale = field_a8c * 100 + 1;
		step = scale * (double)(rate * param_2) * 10.0;
	}
	else
		step = (double)((float)(double)fn_inline_8b4() * param_2) * (field_a8c * 100 + 1) * 10.0;

	bool stopping = false;
	if (helm && !field_a8c)
	{
		helm->fn_0043c108(param_2);
		if (helm->field_f8 && !field_ad4->vfunction43())
			stopping = false;
		else
			stopping = true;
	}
	if (stopping)
	{
		if (field_a88 < 0.0f)
			field_a88 = fn_inline_8b8();
	}
	else if (field_a88 > 0.0f)
	{
		fn_inline_8b8(field_a88);
		field_a88 = -1.0f;
	}

	float wanted = (double)fn_inline_8b8() * (field_a8c * 100 + 1) * factor;
	if (speed < maxSpeed && wanted > 0.0f && !stopping)
	{
		if (speed + 50.0f < maxSpeed)
		{
			if (factor > 1.0f)
			{
				step = (float)(double)((float)(double)((maxSpeed - speed + 50.0f) / 10.0f) / 13.0f) * step;
				if (speed + 100.0f < maxSpeed)
					step = (float)(double)((float)(double)((maxSpeed - speed + 100.0f) / 10.0f) / 13.0f) * step;
			}
			else
				step = (float)(double)((float)(double)((maxSpeed - speed + 50.0f) / 10.0f) / 13.0f) * step;
		}
		speed += step;
		if (speed > maxSpeed)
			speed = maxSpeed;
	}
	else if (speed != maxSpeed || stopping)
	{
		speed -= step * field_940;
		if (speed <= 0.0f)
			field_940 = 4.0f;
		if (speed < maxSpeed && !stopping)
			speed = maxSpeed;
		if (stopping)
			field_8b8 = speed;
	}
	if (speed >= wanted)
		speed = wanted;
	if (speed < 0.0f)
		speed = 0.0f;

	short oldPitch = field_0x92;
	short oldHeading = (field_0x90 - field_92c) & kAngleMask;
	tPoint3 push = field_8d8;
	tPoint3 spin = field_8cc;
	push.x *= param_2;
	push.y *= param_2;
	push.z *= param_2;

	float turn = (float)(double)(turnRate * param_2) + field_a80;
	field_a80 = turn - (short)turn;
	short newHeading = oldHeading + (short)turn;

	turn = (float)(double)(spin.z * param_2) + (float)(double)(rollRate * param_2) + field_a84;
	field_a84 = turn - (short)turn;
	short newRoll = (short)(field_0x94 + turn);

	turn = (float)(double)(spin.x * param_2) + (float)(double)(pitchRate * param_2) + field_a7c;
	field_a7c = turn - (short)turn;
	short newPitch = (short)(oldPitch + turn);

	short pitch = newPitch & kAngleMask;
	short heading = newHeading & kAngleMask;
	short roll = newRoll & kAngleMask;

	short target = vfunction66(0);
	if (heading != target)
	{
		if (turnRate > 0.0f)
		{
			if ((char)fn_00415450(oldHeading, heading, target))
			{
				heading = target;
				field_a80 = 0.0f;
			}
		}
		else
		{
			if ((char)fn_00415450(heading, oldHeading, target))
			{
				heading = target;
				field_a80 = 0.0f;
			}
		}
	}
	if (fField14)
	{
		short targetPitch = *(short *)((char *)fField14 + 0x5e) & kAngleMask;
		if (pitch != targetPitch)
		{
			if (pitchRate > 0.0f)
			{
				if ((char)fn_00415450(oldPitch, pitch, targetPitch))
				{
					pitch = targetPitch;
					field_a7c = 0.0f;
				}
			}
			else
			{
				if ((char)fn_00415450(pitch, oldPitch, targetPitch))
				{
					pitch = targetPitch;
					field_a7c = 0.0f;
				}
			}
		}
	}

	float realSpeed = speed / factor;
	field_ad4->vfunction25(realSpeed * 0.1);
	fn_004177cb(440.0f, 610.0f, 360.0f, param_2);
	((tEntityControlShip *)this)->tEntityControlShip::fn_004177c8(0, 0, 0, *(int *)&param_2);

	heading += field_92c;
	heading &= kAngleMask;
	fn_00417582(&pitch, &heading, &roll, param_2);
	heading &= kAngleMask;
	field_0x92 = pitch;
	field_0x90 = heading;
	field_0x94 = roll;
	float x = Cosine(heading);
	float y = Sine(heading);
	move.x = x;
	move.y = y;
	move = move * realSpeed;
	move = move * param_2;
	move = move + push;

	if (field_8e8 != field_8f4)
	{
		tPoint3 delta = field_900 * param_2;
		float length = field_8e8.mLength();
		float reach = length + delta.mLength();
		if (field_8f4.mLength() > reach)
		{
			move = move + delta;
			field_8e8 = field_8e8 + delta;
			tPoint3 rest = field_8f4 - field_8e8;
			if (rest.mLength() <= 0.01f)
			{
				field_8e8.x = field_8f4.x;
				field_8e8.y = field_8f4.y;
				field_8e8.z = field_8f4.z;
			}
		}
		else
		{
			move = move + (field_8f4 - field_8e8);
			field_8e8.x = field_8f4.x;
			field_8e8.y = field_8f4.y;
			field_8e8.z = field_8f4.z;
		}
	}

	field_8a4 = speed;
	push = field_8d8;
	fn_00416c58(push, param_2);
	field_8d8 = push;
	field_8cc.mSet(0.0f, 0.0f, 0.0f);
	*param_1 = move;
}

// FUNCTION: STARFLEETOP 0x00417b57
void tEntityShip::vfunction38(int aID, bool aValue)
{
	tTractorSystem *tractor = field_ad4->vfunction75();
	if (!tractor)
		tPhysicalEntity::vfunction38(aID, aValue);
	else if (tractor->fn_004546f0(aID, aValue))
		tPhysicalEntity::vfunction38(aID, aValue);
}

// FUNCTION: STARFLEETOP 0x00417b92
void tEntityShip::vfunction39(int aID)
{
	tPhysicalEntity::vfunction39(aID);
	tTractorSystem *tractor = field_ad4->vfunction75();
	if (tractor && tractor->field_144 == aID)
		tractor->fn_004546e1();
}
