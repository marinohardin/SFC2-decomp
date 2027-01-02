// Unit:      unsorted/fn_0052E000.cpp
// Functions: 0x0052e000 to 0x0052ecf4, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>
#include <string>
#include "Tiger/tstring.h"
#define fn_0052E000_cpp 1	// see tObject_0092deb4.h
#include "Source/network/NetMsgClass.h"	// MATCH-ONLY: before tEntity.h's "class tNetMsg", for mQueueMsg's symbol
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0052db22_elem.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "Common/Crypto/CRC32.h"
#include "unsorted/fn_0053106a_owner.h"
#include "unsorted/fn_00531079_target.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tMapObject.h"
#include "Tiger/tvectormath.h"




































void fn_005bd317(void* dest, const void* src);

// HYPOTHESIS: the library's tree insert step (link and rebalance), as 0x004c6f38, for that value.
// FUNCTION: STARFLEETOP 0x0052e000
fn_0052e144_Iterator fn_0052e000_tree::fn_0052e000(fn_0052e144_Node* x, fn_0052e144_Node* y, const fn_0052e000_value& v)
{
	fn_0052e144_Node* z = (fn_0052e144_Node*)::operator new(sizeof(fn_0052e144_Node));
	z->parent = y;
	z->color = 0;
	z->isnil = 0;
	z->left = m_nil;
	z->right = m_nil;
	fn_005bd317(&z->value, &v);
	++m_size;
	if (y == m_head || x != m_nil || v.key < y->value.key)
	{
		y->left = z;
		if (y == m_head)
		{
			m_head->parent = z;
			m_head->right = z;
		}
		else if (y == m_head->left)
			m_head->left = z;
	}
	else
	{
		y->right = z;
		if (y == m_head->right)
			m_head->right = z;
	}
	for (x = z; x != m_head->parent && x->parent->color == 0; )
		if (x->parent == x->parent->parent->left)
		{
			y = x->parent->parent->right;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->right)
				{
					x = x->parent;
					fn_00556fd0(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526(x->parent->parent);
			}
		}
		else
		{
			y = x->parent->parent->left;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->left)
				{
					x = x->parent;
					fn_00558526(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0(x->parent->parent);
			}
		}
	m_head->parent->color = 1;
	return fn_0052e144_Iterator(z);
}

// FUNCTION: STARFLEETOP 0x0052e144
void fn_0052e144_Iterator::fn_0052e144()
{
	if (!ptr->right->isnil) {
		fn_0052e144_Node* r = ptr->right;
		while (!r->left->isnil)
			r = r->left;
		ptr = r;
	} else {
		fn_0052e144_Node* node;
		while (ptr == (node = ptr->parent)->right)
			ptr = node;
		if (ptr->right != node)
			ptr = node;
	}
}

// FUNCTION: STARFLEETOP 0x0052e176
fn_0052db22_elem & fn_0052db22_elem::fn_0052e176(const fn_0052db22_elem & other)
{
	m_00 = other.m_00;
	m_04 = other.m_04;
	m_08 = other.m_08;
	m_0c = other.m_0c;
	m_10 = other.m_10;
	m_14 = other.m_14;
	m_24 = other.m_24;
	m_28 = other.m_28;
	m_2c = other.m_2c;
	m_2d = other.m_2d;
	return *this;
}

extern int g_00c2f2e0;
extern char g_00c2f2e4;
extern HANDLE g_00859a9c;	// the search 0x0052e41e keeps open, or INVALID_HANDLE_VALUE
extern const float g_007b04f0;

// HYPOTHESIS: the callbacks 0x0052e41e hands to the script; their arguments are not known.
void __stdcall fn_0052ea12(fn_0052ea12_arg *a1);
void __stdcall fn_0052ecf4(tShipSystemsInfo *aInfo);
void fn_005309cd();
void fn_00531022();
void __stdcall fn_0053080e(int aPlayer, const char *aText, int a3, int a4);

#include "unsorted/fn_0052e3a5_owner.h"























// HYPOTHESIS: each registers at exit the cleanup at 0x004bd431 for a global, as 0x0041b33f.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0052e1cd
void fn_0052db22_elem::fn_0052e1cd()
{
	typedef std::string fn_0052e1cd_string;
	m_14.~fn_0052e1cd_string();
}

// FUNCTION: STARFLEETOP 0x0052e216
void fn_0052e216()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0052e222
void fn_0052e222()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0052e22e
void fn_0052e22e()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x0052e23f
tMatrix g_00c2f2e8;

// HYPOTHESIS: an array of 0x10000 map objects at 0x0096f2e0, a static member since its destructor
// is guarded (the byte at 0x0096f2d8); neither the class nor the member has a known name.
class g_0096f2e0_Owner
{
public:
	static tMapObject	g_0096f2e0[0x10000];
};

// FUNCTION: STARFLEETOP 0x0052e283
// FUNCTION: STARFLEETOP 0x0052e277
// FUNCTION: STARFLEETOP 0x0052e25b
tMapObject g_0096f2e0_Owner::g_0096f2e0[0x10000];

// FUNCTION: STARFLEETOP 0x0052e2aa
fn_0052e3a5_owner::fn_0052e3a5_owner(int a1)
	: m_58(0)
{
	m_04 = 0;
	m_198 = a1;
	m_00 = 0;
	g_00c2f2e0 = -1;
	g_00c2f2e4 = 0;
	{
		tString path("assets/scripts/");
		reinterpret_cast<fn_0053106a_owner *>(this)->fn_0053106a(path);
	}
	m_190 = 0;
	m_194 = 0;
}

// FUNCTION: STARFLEETOP 0x0052e347
fn_0052e3a5_owner::~fn_0052e3a5_owner()
{
	fn_0052e3a5();
	delete m_190;
}

// FUNCTION: STARFLEETOP 0x0052e3a5
void fn_0052e3a5_owner::fn_0052e3a5()
{
	if (m_04) {
		if (g_p0090bed4) {
			g_p0090bed4->fn_00522d1f();
		}
		FreeLibrary(m_04);
		m_04 = 0;
		m_00 = 0;
		g_00c2f2e0 = -1;
		fn_00531350();
	}
	m_58 = 0;
	m_18c = 0;
}

// FUNCTION: STARFLEETOP 0x0052e3e7
int fn_0052e3a5_owner::fn_0052e3e7(const char *aName)
{
	m_04 = LoadLibraryA(aName);
	if (!m_04) {
		return 1;
	}
	FARPROC entry = GetProcAddress(m_04, "ScriptEntry");
	if (!entry) {
		return 2;
	}
	m_00 = (void *)entry();
	return 0;
}

// FUNCTION: STARFLEETOP 0x0052e41e
int fn_0052e3a5_owner::fn_0052e41e(const char *aName)
{
	fn_0052e3a5();
	tString path;
	m_30 = aName;
	if (m_30 == "NextInCycle") {
		WIN32_FIND_DATAA data;
		if (g_00859a9c == INVALID_HANDLE_VALUE || !FindNextFileA(g_00859a9c, &data)) {
			path = m_08 + "*.scr";
			g_00859a9c = FindFirstFileA(path.mCharStr(), &data);
			if (g_00859a9c == INVALID_HANDLE_VALUE) {
				return 1;
			}
		}
		m_30 = data.cFileName;
	}
	path = m_08 + m_30;
	int result = fn_0052e3e7(path.mCharStr());
	if (result == 0) {
		m_58 = 1;
		if (!m_190) {
			m_190 = new tCRC32;
		}
		m_194 = m_190->CalcFileCRC(path.mCharStr());
		((fn_00531079_target *)m_00)->v14(fn_0052ea12);
		((fn_00531079_target *)m_00)->v13(fn_0052ecf4);
		((fn_00531079_target *)m_00)->v15(fn_0053080e);
		((fn_00531079_target *)m_00)->v17(fn_005309cd);
		((fn_00531079_target *)m_00)->v16(fn_00531022);
		((fn_00531079_target *)m_00)->v0();
		gObject_0096ed60.fn_0052be58();
		m_5c.fn_00529e49(((fn_00531079_target *)m_00)->v10());
		m_5c.m_04 = m_30.mCharStr();
		bool ready = ((fn_00531079_target *)m_00)->v11(g_007b04f0);
		if (!ready) {
			result = 3;
			m_58 = 0;
		}
	}
	return result;
}

#include "unsorted/fn_0052e645_owner.h"









// FUNCTION: STARFLEETOP 0x0052e645
int fn_0052e645_owner::fn_0052e645()
{
	return m_194;
}

// HYPOTHESIS: the mission object 0x005edc3b returns; 0x005ee289 answers a flag.
class fn_0052e64c_mission
{
public:
	bool fn_005ee289();
};

class tMatchedMission;
tMatchedMission *fn_005edc3b();

// HYPOTHESIS: the record the owner fills with its name (+0x30) and kind (+0xa0) and hands to slot 1
// of the object at +0x0.
class fn_0052e64c_elem
{
public:
	std::string	m_00;
	char	pad10[0xc];
	int	m_1c;
	char	pad20[0x204];
	int	m_224;
};

class fn_0052e64c_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1(fn_0052e64c_elem * a1);
};

#include "unsorted/fn_0052e64c_owner.h"
// The declaration that stood here is in that header; the blank lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0052e64c
void fn_0052e64c_owner::fn_0052e64c(fn_0052e64c_elem * a1)
{
	a1->m_00 = m_30.mCharStr();
	int kind = m_a0;
	a1->m_1c = kind;
	if (kind != 5) {
		a1->m_224 = reinterpret_cast<fn_0052e64c_mission *>(fn_005edc3b())->fn_005ee289();
	}
	m_00->vfunction1(a1);
}

// HYPOTHESIS: the models of the fleets' ships, by the kind of the owner; each is loaded once.
class tObject_00413a8d_arg;
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

extern tObject_00413a8d_arg *g_00c2f32c;
extern tObject_00413a8d_arg *g_00c2f330;
extern tObject_00413a8d_arg *g_00c2f334;
extern tObject_00413a8d_arg *g_00c2f338;
extern tObject_00413a8d_arg *g_00c2f33c;
extern tObject_00413a8d_arg *g_00c2f340;
extern tObject_00413a8d_arg *g_00c2f344;
extern tObject_00413a8d_arg *g_00c2f348;
extern tObject_00413a8d_arg *g_00c2f34c;
extern tObject_00413a8d_arg *g_00c2f350;
extern tObject_00413a8d_arg *g_00c2f354;
extern tObject_00413a8d_arg *g_00c2f358;
extern tObject_00413a8d_arg *g_00c2f35c;
extern tObject_00413a8d_arg *g_00c2f360;
extern tObject_00413a8d_arg *g_00c2f364;
extern tObject_00413a8d_arg *g_00c2f368;
extern tObject_00413a8d_arg *g_00c2f36c;
extern tObject_00413a8d_arg *g_00c2f370;
extern tObject_00413a8d_arg *g_00c2f374;
extern tObject_00413a8d_arg *g_00c2f378;
extern tObject_00413a8d_arg *g_00c2f37c;
extern tObject_00413a8d_arg *g_00c2f380;
extern tObject_00413a8d_arg *g_00c2f384;
extern tObject_00413a8d_arg *g_00c2f388;
extern tObject_00413a8d_arg *g_00c2f38c;
extern tObject_00413a8d_arg *g_00c2f390;
extern tObject_00413a8d_arg *g_00c2f394;
extern tObject_00413a8d_arg *g_00c2f398;
extern tObject_00413a8d_arg *g_00c2f39c;
extern tObject_00413a8d_arg *g_00c2f3a0;
extern tObject_00413a8d_arg *g_00c2f3a4;

extern char g_00c2f3a8;

// FUNCTION: STARFLEETOP 0x0052e6a0
void fn_0052e6a0(int a1)
{
	if (g_00c2f3a8) {
		switch (a1) {
		case 0:
			if (g_00c2f32c == 0)
				g_00c2f32c = fn_0042f39a("assets/models/fbch/fbch.mod");
			if (g_00c2f330 == 0)
				g_00c2f330 = fn_0042f39a("assets/models/fca/fca.mod");
			if (g_00c2f334 == 0)
				g_00c2f334 = fn_0042f39a("assets/models/fcl/fcl.mod");
			if (g_00c2f338 == 0)
				g_00c2f338 = fn_0042f39a("assets/models/fdd/fdd.mod");
			if (g_00c2f33c == 0)
				g_00c2f33c = fn_0042f39a("assets/models/fff/fff.mod");
			break;
		case 1:
			if (g_00c2f340 == 0)
				g_00c2f340 = fn_0042f39a("assets/models/kca/kca.mod");
			if (g_00c2f344 == 0)
				g_00c2f344 = fn_0042f39a("assets/models/kcl/kcl.mod");
			if (g_00c2f348 == 0)
				g_00c2f348 = fn_0042f39a("assets/models/kdd/kdd.mod");
			if (g_00c2f34c == 0)
				g_00c2f34c = fn_0042f39a("assets/models/kff/kff.mod");
			break;
		case 2:
			if (g_00c2f350 == 0)
				g_00c2f350 = fn_0042f39a("assets/models/rca/rca.mod");
			if (g_00c2f354 == 0)
				g_00c2f354 = fn_0042f39a("assets/models/rcl/rcl.mod");
			if (g_00c2f358 == 0)
				g_00c2f358 = fn_0042f39a("assets/models/rdd/rdd.mod");
			if (g_00c2f35c == 0)
				g_00c2f35c = fn_0042f39a("assets/models/rde/rde.mod");
			if (g_00c2f360 == 0)
				g_00c2f360 = fn_0042f39a("assets/models/rdk/rdk.mod");
			if (g_00c2f364 == 0)
				g_00c2f364 = fn_0042f39a("assets/models/rff/rff.mod");
			if (g_00c2f368 == 0)
				g_00c2f368 = fn_0042f39a("assets/models/rfa/rfa.mod");
			if (g_00c2f36c == 0)
				g_00c2f36c = fn_0042f39a("assets/models/rln/rln.mod");
			if (g_00c2f370 == 0)
				g_00c2f370 = fn_0042f39a("assets/models/rfr/rfr.mod");
			break;
		case 3:
			if (g_00c2f374 == 0)
				g_00c2f374 = fn_0042f39a("assets/models/lca/lca.mod");
			if (g_00c2f378 == 0)
				g_00c2f378 = fn_0042f39a("assets/models/lcl/lcl.mod");
			if (g_00c2f37c == 0)
				g_00c2f37c = fn_0042f39a("assets/models/lff/lff.mod");
			break;
		case 4:
			if (g_00c2f380 == 0)
				g_00c2f380 = fn_0042f39a("assets/models/fca/hca.mod");
			if (g_00c2f384 == 0)
				g_00c2f384 = fn_0042f39a("assets/models/hcl/hcl.mod");
			if (g_00c2f388 == 0)
				g_00c2f388 = fn_0042f39a("assets/models/hff/hff.mod");
			break;
		case 5:
			if (g_00c2f38c == 0)
				g_00c2f38c = fn_0042f39a("assets/models/gca/gca.mod");
			if (g_00c2f390 == 0)
				g_00c2f390 = fn_0042f39a("assets/models/gcl/gcl.mod");
			if (g_00c2f394 == 0)
				g_00c2f394 = fn_0042f39a("assets/models/gff/gff.mod");
			break;
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			if (g_00c2f398 == 0)
				g_00c2f398 = fn_0042f39a("assets/models/pff/pff.mod");
			if (g_00c2f39c == 0)
				g_00c2f39c = fn_0042f39a("assets/models/pca/pca.mod");
			if (g_00c2f3a0 == 0)
				g_00c2f3a0 = fn_0042f39a("assets/models/pdn/pdn.mod");
			if (g_00c2f3a4 == 0)
				g_00c2f3a4 = fn_0042f39a("assets/models/pndn/pndn.mod");
			break;
		}
	}
}

// HYPOTHESIS: a free function, as 0x0052ea0a is: its caller (0x0047ab69) loads no object for it.
extern char g_00c2f3a8;






// FUNCTION: STARFLEETOP 0x0052ea02
void fn_0052ea02()
{
	g_00c2f3a8 = 1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c2f3a8;

#include "unsorted/fn_0052ea0a.h"

// FUNCTION: STARFLEETOP 0x0052ea0a
void fn_0052ea0a()
{
	g_00c2f3a8 = 0;
}

#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0045a7c2_Object.h"
#include "unsorted/fn_0051d5d9_Holder.h"
#include "unsorted/fn_0096e7c8_Object.h"
#include "unsorted/tApplication.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"

extern fn_0040a621_List g_008949a0;
extern tEntityMgr g_008e1060;
extern char g_00c2f2e5;	// set by the object at 0x0090bed4 when 0x0052ec40 may stop waiting
fn_0045a7c2_Object *fn_0045a7c2();
void __fastcall fn_00522da1(char *self, int, int param_1, int param_2);
char __fastcall fn_00522dc6(fn_0090bed4_Object *self, int, int param_1, int param_2, int param_3, float param_4);

// HYPOTHESIS: what a script library hands to 0x0052ea12: the ship, then values for the caller.
struct fn_0052ea12_arg : public fn_0045c2be_arg
{
	int	m_48;
	int	m_4c;	// a race, as 0x0052e6a0 takes it
	char	m_50[0x58 - 0x50];
	int	m_58;	// result: a value of the ship's type, or -1 when the type is not known
	int	m_5c;	// result: a copy of m_04
};

// FUNCTION: STARFLEETOP 0x0052ea12
void __stdcall fn_0052ea12(fn_0052ea12_arg *a1)
{
	// MATCH-ONLY: the original calls 0x00522da1 and 0x00522dc6 as members; their units write them as
	// __fastcall functions with a dummy edx argument, which would load edx here.
	union {
		void (__fastcall *function)(char *, int, int, int);
		void (fn_0090bed4_Object::*member)(int, int);
	} first;
	union {
		char (__fastcall *function)(fn_0090bed4_Object *, int, int, int, int, float);
		char (fn_0090bed4_Object::*member)(int, int, int, float);
	} second;
	first.function = fn_00522da1;
	second.function = fn_00522dc6;

	if (g_p008cc580->vfunction5("Debug", "PreloadShips", 1))
		fn_0052e6a0(a1->m_4c);
	std::string found("");
	const char *name = 0;
	if (a1->m_2c) {
		tObject_00423831_entity *entity = g_008e1060.fn_0042496f(a1->m_28);
		if (entity)
			name = (char *)entity + 0x87d;	// HYPOTHESIS: the name of the entity's ship type
	} else if (a1->m_08 == -1) {
		name = a1->m_00;
	} else {
		gObject_0096ed60.fn_0052ca57(a1, &found);
		name = found.c_str();
	}
	tShipSpecs specs;
	if (!g_008949a0.dc_FindShipSpecs(name, &specs)) {
		a1->m_58 = -1;
		return;
	}
	a1->m_0c = specs.m_5dc;
	a1->m_08 = specs.m_34;
	a1->m_58 = specs.m_34;
	a1->m_5c = a1->m_04;
	g_p0090bed4->fn_00522d5f(a1->m_24, a1->m_20, specs.m_5dc, specs.m_34);
	if (a1->m_58 >= 3)
		(g_p0090bed4->*first.member)(a1->m_24, a1->m_20);
	bool mine = false;
	for (int i = 0; i < 20; i++) {
		if (gObject_0096ed60.fn_0052dab9(i, a1->m_20) == 6
			&& (g_p0090bed4->*second.member)(i, a1->m_20, a1->m_24, a1->m_0c)
			&& gObject_0092deb4->vfunction33() == i)
			mine = true;
	}
	if (!a1->m_2c) {
		C_0052ccf9 *record = gObject_0096ed60.fn_0052ccf9();
		int index = record->m_400;
		record->m_404[index] = *a1;
		record->m_404[index].m_08 = a1->m_58;
		record->m_404[index].m_00 = a1->m_00 ? a1->m_00 : specs.m_14;
		record->m_404[index].m_40 = a1->m_40;
		if (mine && record->m_14ec == -1)
			record->m_14ec = index;
		if (g_00c2f2e4)
			g_0090bf18.fn_0045c2be(&record->m_404[index]);
		else
			record->m_400++;
	}
}

// HYPOTHESIS: hands the ships of the mission's record to the object at 0x0090bf18, and those added
// while it waits for the flag at 0x00c2f2e5.
// FUNCTION: STARFLEETOP 0x0052ec40
void __stdcall fn_0052ec40(C_0052ccf9 *aRecord)
{
	((fn_00426e9b_Class *)gObject_0090be60)->fn_00426ed2();
	if (!gObject_0092deb4->vfunction57())
		g_0090bf18.fn_0045a51a();
	int i = 0;
	g_p0090bed4->fn_00522c93(&g_00c2f2e5, 1);
	while (i < aRecord->m_400 || !g_00c2f2e5) {
		if (i < aRecord->m_400)
			g_0090bf18.fn_0045c2be(&aRecord->m_404[i++]);
		if (!g_00c2f2e5) {
			fn_0045a7c2()->v44();
			((fn_0051d5d9_Holder *)&g_0096e7c8)->fn_0051d7cf();
		}
	}
	g_00c2f2e4 = 1;
}

// FUNCTION: STARFLEETOP 0x0052ecdf
void fn_0052e3a5_owner::fn_0052ecdf()
{
	if( m_00 )
	{
		m_18c = 1;
		((fn_00531079_target*)m_00)->v2();
	}
}

#include "Source/network/tNetMsg_Header.h"
#include "unsorted/C_005306c2.h"
#include "unsorted/C_00530b76.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_0043249c_owner.h"
#include "unsorted/fn_0052da1d_owner.h"
#include "unsorted/fn_0052dadd_owner.h"
#include "unsorted/fn_005315bd_owner.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tCommandDestination.h"
#include "unsorted/tCommandHelmDefendEntity.h"
#include "unsorted/tCommandHelmFireProbe.h"
#include "unsorted/tCommandHelmFollowEntity.h"
#include "unsorted/tCommandHelmMoveObject.h"
#include "unsorted/tCommandHelmPatrol.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAddItemToStores.h"
#include "unsorted/tNetMsg_kBriefingText.h"
#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"
#include "unsorted/tNetMsg_kDamageORHealSystem.h"
#include "unsorted/tNetMsg_kGetHealthOfSystem.h"
#include "unsorted/tNetMsg_kGetItemAmountFromStores.h"
#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"
#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kPlayerStatusChange.h"
#include "unsorted/tNetMsg_kRemoveItemFromStores.h"
#include "unsorted/tNetMsg_kSetFinalDestination.h"
#include "unsorted/tNetMsg_kSetGoalIndicator.h"
#include "unsorted/tNetMsg_kSetItemInStores.h"
#include "unsorted/tNetMsg_kSetPercentage.h"
#include "unsorted/tNetMsg_kSetShipPlayerControlled.h"
#include "unsorted/tNetMsg_kSetTeamRelation.h"
#include "unsorted/tNetMsg_kShipCanTarget.h"
#include "unsorted/tNetMsg_kShipTargetable.h"
#include "unsorted/tNetMsg_kTrackDistanceFromTarget.h"
#include "unsorted/tObject_00522c00.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShipSystemsInfo.h"
#include "unsorted/tShuttleBaySystem.h"

int fn_00533b80(char a1, int* a2);
float fn_00530736(const tPoint3 *aPoint);
float fn_005307a0(const tPoint3 &aFirst, float aFirstRadius, const tPoint3 &aSecond, float aSecondRadius);
void fn_005307d9(tEntity *aEntity, float aSpeed);
void fn_0060def5(char* record);
long fn_004d338b( long arg1 );
void fn_004d39aa( long arg1 );
void fn_004d39d6( long arg1 );

// MATCH-ONLY: the arguments these four are handed here; their claimed declarations say int where a
// byte or a float is passed, and the cast of the member keeps those symbols.
typedef void (tAICaptain::*fn_0052ecf4_officer)(int, char);
typedef void (tAICaptain::*fn_0052ecf4_cloak)(char);
typedef void (tNetMsg_kGetPercentAtMark_Trigger::*fn_0052ecf4_percentMark)(int, float, unsigned char);
typedef void (tNetMsg_kGetItemAmountFromStoresAtMark::*fn_0052ecf4_itemMark)(int, int, float, unsigned char);

// HYPOTHESIS: the callback a script library makes its requests through: fAction says what is asked,
// fInt32[0] often which kind, and the answer goes back in the same structure. The actions of the
// first switch need no ship; those of the second act on the ship fShipEntityID names.
// FUNCTION: STARFLEETOP 0x0052ecf4
void __stdcall fn_0052ecf4(tShipSystemsInfo *aInfo)
{
	tEntityShip *ship = 0;
	tMapPoint square;

	switch ((int)aInfo->fAction)
	{
	case 0x40000000:
		{
			for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
			{
				((vfunction33_result *)entity)->fn_004102a0(0);
				tEntityShip *found = (tEntityShip *)g_008e1060.fn_004249c0(entity);
				if (found)
					found->fn_0041a164();
			}
			if (gNetControl.fn_004317c3())
				gNetControl.mQueueMsg(0, 0x50, -1, -1.0);
		}
		return;
	case 0x20000000:
		{
			c_0043127f_node *player = gNetControl.fn_00431523(aInfo->fTeam);
			switch (aInfo->fInt32[0])
			{
			case 0:
				if (player)
				{
					int id = player->field_68;
					gNetControl.mQueueMsg(0, 0x47, id, -1, -1.0);
				}
				else
					gNetControl.mQueueMsg(0, 0x47, gNetControl.fn_004324ab(), -1, -1.0);
				break;
			case 1:
				{
					char *buffer = new char[aInfo->fText.mStrLen() + 1];
					std::string text(aInfo->fText.mCharStr(buffer));
					delete[] buffer;
					C_00530b76 lines;
					lines.fn_00530c03(text);
					for (int i = 0; i < lines.m_000; i++)
					{
						tNetMsg_kBriefingText msg;
						msg.fField4 = lines.m_0fc[i];
						if (player)
						{
							int id = player->field_68;
							gNetControl.mQueueMsg(&msg, 0x48, id, -1, -1.0);
						}
						else
							gNetControl.mQueueMsg(&msg, 0x48, gNetControl.fn_004324ab(), -1, -1.0);
					}
				}
				break;
			case 2:
				if (gNetControl.fn_004317c3())
				{
					tNetMsg_kPlayerStatusChange msg;
					msg.fField4 = aInfo->fInt32[1];
					msg.fField8 = aInfo->fInt32[2];
					msg.fFieldC = aInfo->fInt32[3];
					msg.fField10 = aInfo->fInt32[4];
					if (player)
					{
						int id = player->field_68;
						gNetControl.mQueueMsg(&msg, 0x49, id, -1, -1.0);
					}
					else
						gNetControl.mQueueMsg(&msg, 0x49, gNetControl.fn_004324ab(), -1, -1.0);
				}
				break;
			}
		}
		break;
	case 0x80:
		if (g_0090b734)
		{
			square = g_0090b734->dc_FindObject(tMapObjectType((eMapObjectType)aInfo->fInt32[0], aInfo->fInt32[1], (eMapObjectType)aInfo->fInt32[0], ""));
			aInfo->fGridX = square.x;
			aInfo->fGridY = square.y;
		}
		return;
	case 0x40:
		{
			int number = 0;
			int type = fn_00533b80((char)aInfo->fInt32[0], &number);
			tMapObjectType object((eMapObjectType)type, number, kObjectEmptySpace, "");
			g_0090b734->dc_PlaceObject(object, aInfo->fGridX, aInfo->fGridY);
		}
		return;
	case 0x10:
		aInfo->fInt32[0] = gObject_0092deb4->vfunction90();
		aInfo->fInt32[1] = gObject_0092deb4->vfunction92();
		aInfo->fInt32[2] = gObject_0092deb4->vfunction27();
		return;
	case 8:
		if (aInfo->fInt32[1] == 0)
		{
			g_0084b47c->vfunction7(aInfo->fInt32[0], 0);
		}
		else if (aInfo->fInt32[1] == 1)
		{
			if (aInfo->fInt32[2])
				g_0084b47c->vfunction8(g_00c2f2e0);
			g_00c2f2e0 = g_0084b47c->vfunction7(aInfo->fInt32[0], -1);
		}
		else if (aInfo->fInt32[1] == 2)
		{
			aInfo->fInt32[0] = g_0084b47c->vfunction5(g_00c2f2e0);
		}
		return;
	case 4:
		if (aInfo->fInt32[1] == -1 && aInfo->fInt32[2] == -1)
		{
			gNetControl.mQueueMsg(aInfo, 0x46, -1, -1.0);
		}
		else
		{
			c_0043127f_node *player = gNetControl.fn_00431523(aInfo->fInt32[4]);
			if (player)
				gNetControl.mQueueMsg(aInfo, 0x46, player->field_68, -1, -1.0);
			else
				gNetControl.mQueueMsg(aInfo, 0x46, gNetControl.fn_004324ab(), -1, -1.0);
		}
		return;
	case 2:
		gObject_0092deb4->vfunction73(aInfo->fInt32[1], aInfo->fInt32[2], aInfo->fInt32[0]);
		return;
	case 0x800:
		{
			aInfo->fText.mStrLen();
			int position = aInfo->fText.find("^", 0);
			tString section = aInfo->fText.substr(0, position);
			tString key = aInfo->fText.substr(position + 1);
			aInfo->fInt32[0] = g_p008cc580->vfunction5(section.mCharStr(), key.mCharStr(), 0);
		}
		return;
	case 0x200:
		{
			float time = aInfo->fFloat[0];
			fn_0052dadd_owner key;
			key.m_0 = aInfo->fInt32[1];
			key.m_4 = aInfo->fInt32[2];
			key.m_8 = aInfo->fInt32[3];
			int kind = aInfo->fInt32[0];
			if (kind == 4)
				gObject_0096ed60.fn_0052c2d2(key, 0, time);
			else if (kind == 3)
				gObject_0096ed60.fn_0052c2d2(key, 1, time);
			else if (kind == 0)
				gObject_0096ed60.fn_0052ccf9()->m_14f4 = (int)time;
			else if (kind == 5)
				gObject_0096ed60.fn_0052c36b(key);
			else
			{
				c_0046aa10_message msg;
				msg.m_04 = (int)time;
				msg.m_08 = key.m_0;
				msg.m_0C = key.m_4;
				msg.m_10 = key.m_8;
				if (kind == 2)
					msg.id = 0x10034;
				else if (kind == 1)
					msg.id = 0x10033;
				else
					return;
				fn_0046aa2b(&msg);
			}
		}
		return;
	case 0x20:
		{
			c_0046aa10_message msg;
			switch (aInfo->fInt32[0])
			{
			case 0:
				msg.id = 0x10011;
				break;
			case 1:
				msg.id = 0x1000f;
				break;
			case 2:
				msg.id = 0x10010;
				break;
			default:
				aInfo->fInt32[0] = fn_004d338b(0x1009b);
				return;
			}
			fn_0046aa2b(&msg);
		}
		return;
	case 0x40000:
		{
			tNetMsg_kSetTeamRelation msg;
			msg.fField4 = aInfo->fInt32[1];
			msg.fField8 = aInfo->fInt32[2];
			msg.fFieldC = aInfo->fInt32[0];
			msg.fField10 = aInfo->fInt32[3];
			msg.fField14 = aInfo->fFloat[0];
			gNetControl.mQueueMsg(&msg, 0x4a, -1, -1.0);
		}
		return;
	case 0x20000:
		return;
	case 0x800000:
		fn_0060def5((char *)&aInfo->fText);
		return;
	case 0x1000000:
		if (aInfo->fTextPtr)
		{
			if (aInfo->fInt32[0])
				fn_004d39aa((long)aInfo->fTextPtr);
			else
				fn_004d39d6((long)aInfo->fTextPtr);
		}
		else
		{
			tNetMsg_kSetGoalIndicator msg;
			msg.fField4 = aInfo->fInt32[0];
			msg.fField8 = aInfo->fShipEntityID;
			msg.fFieldC = aInfo->fGridX;
			msg.fField10 = aInfo->fGridY;
			msg.fField14 = aInfo->fInt32[2];
			int player;
			if (msg.fField14 != -1)
				player = g_008e1060.fn_0042370f(msg.fField14);
			else
				player = gNetControl.fn_004324ab();
			gNetControl.mQueueMsg(&msg, 0x4e, player, -1, -1.0);
		}
		return;
	case 1:
		if (aInfo->fInt32[0] == 0x80 && aInfo->fShipEntityID == 0)
		{
			square = g_0090b734->dc_FindObject(tMapObjectType((eMapObjectType)aInfo->fInt32[1], aInfo->fInt32[2], (eMapObjectType)aInfo->fInt32[1], ""));
			tPoint3 first = g_0090b734->dc_ConvertSquareToLocation(square);
			float firstRadius = fn_00530736(&first);
			square = g_0090b734->dc_FindObject(tMapObjectType((eMapObjectType)aInfo->fInt32[3], aInfo->fInt32[4], (eMapObjectType)aInfo->fInt32[3], ""));
			tPoint3 second = g_0090b734->dc_ConvertSquareToLocation(square);
			aInfo->fFloat[0] = fn_005307a0(first, firstRadius, second, fn_00530736(&second));
			return;
		}
		ship = (tEntityShip *)g_008e1060.fn_0042496f(aInfo->fShipEntityID);
		break;
	case 0x80000000:
		switch (aInfo->fInt32[0])
		{
		case 1:
		case 0x20:
			break;
		case 2:
			aInfo->fTextPtr = ((fn_0052da1d_owner *)&gObject_0096ed60)->fn_0052da1d();
			break;
		case 4:
			{
				C_005306c2 record;
				record.m_000 = aInfo->fTeam;
				record.m_004 = aInfo->fInt32[1];
				record.m_008 = aInfo->fInt32[2];
				record.m_00c = aInfo->fInt32[3];
				record.m_010 = aInfo->fInt32[4];
				record.m_024 = (int)aInfo->fFloat[0];
				record.m_028 = (int)aInfo->fFloat[1];
				if (aInfo->fFloat[2] != 0.0f)
					record.m_02c = 1;
				else
					record.m_02c = 0;
				if (aInfo->fFloat[3] != 0.0f)
					record.m_02d = 1;
				else
					record.m_02d = 0;
				if (aInfo->fTextPtr)
					record.m_014 = aInfo->fTextPtr;
				else
					record.m_014 = "";
				((fn_005315bd_owner *)&gObject_0096ed60)->fn_005315bd((int)&record);
			}
			break;
		case 8:
			gNetControl.mQueueMsg(0, 0x4f, -1, -1.0);
			break;
		case 0x10:
			{
				tMatchedMission *current = fn_005edc3b();
				if (current)
				{
					// MATCH-ONLY: 0x00427145 returns a copy of the mission by value, and the original's
					// local is that result. Its claimed declaration spells the hidden result pointer
					// out as a parameter, so this holds the storage the call fills. (Called through a
					// by-value member pointer, VC6 copies the result again.)
					char mission[sizeof(tMatchedMission)];
					reinterpret_cast<fn_00427145_Owner *>(current)->fn_00427145((fn_00427145_Owner *)mission);
					aInfo->fGridX = ((tMatchedMission *)mission)->field_84.fLocationWhoHexFlags;
					aInfo->fGridY = ((tMatchedMission *)mission)->field_84.fLocationObjectFlags;
					((tMatchedMission *)mission)->tMatchedMission::~tMatchedMission();
				}
			}
			break;
		case 0x40:
			aInfo->fInt32[1] = gObject_0090b730.fn_0060ca9e();
			break;
		case 0x80:
		case 0x100:
		case 0x200:
		case 0x400:
			g_008e1060.fn_0042496f(aInfo->fShipEntityID);
			break;
		default:
			return;
		}
		// The ship is looked up here too.
	default:
		ship = (tEntityShip *)g_008e1060.fn_0042496f(aInfo->fShipEntityID);
		break;
	}

	if (ship)
	{
		tPoint3 point;
		switch ((int)aInfo->fAction)
		{
		case 0x10000:
			((vfunction33_result *)ship)->fn_004102a0(aInfo->fInt32[0]);
			break;
		case 0x400:
			{
				square.x = (short)aInfo->fGridX;
				square.y = (short)aInfo->fGridY;
				point = g_0090b734->dc_ConvertSquareToLocation(square);
				float range = abs((int)aInfo->fFloat[0]) * 10.0f;
				range += fn_00530736(&point);
				range -= ship->vfunction14();
				if (aInfo->fFloat[0] < 0.0)
				{
					if (fn_005307a0(ship->fCurrPos, ship->vfunction14(), point, range) == 0.0)
						range = -range;
				}
				// MATCH-ONLY: the local decides which of the two globals the compiler keeps in a register.
				fn_0043249c_owner *net = (fn_0043249c_owner *)&gNetControl;
				if (net->fn_0043249c(g_008e1060.fn_0042370f(ship->fID)))
				{
					ship->field_918 = point;
					ship->field_924 = range;
					((vfunction33_result *)ship)->fn_004102a0(aInfo->fInt32[0]);
				}
				else
				{
					tNetMsg_kTrackDistanceFromTarget msg;
					msg.fField4 = aInfo->fInt32[0];
					msg.fField8 = range;
					msg.fFieldC = ship->fID;
					msg.fField10 = point;
					gNetControl.mQueueMsg(&msg, 0x4c, g_008e1060.fn_0042370f(msg.fFieldC), -1, -1.0);
				}
			}
			break;
		case 0x100:
			{
				square = g_0090b734->dc_ConvertLocationToSquare(((tObject_0042496f *)ship)->fn_00422cba());
				aInfo->fGridX = square.x;
				aInfo->fGridY = square.y;
			}
			break;
		case 0x2000:
			{
				bool found = false;
				if (aInfo->fGridX < 0 && aInfo->fGridY < 0)
				{
					point = g_0090b734->dc_GetShipEnd(aInfo->fInt32[0], &found);
				}
				else if (aInfo->fGridY < 0)
				{
					aInfo->fGridX++;
					tMapObjectType object(kObjectShipEnd, aInfo->fGridX, kObjectShipEnd, "");
					square = g_0090b734->dc_FindObject(object);
					point = g_0090b734->dc_ConvertSquareToLocation(square);
					found = true;
				}
				else
				{
					square.x = (short)aInfo->fGridX;
					square.y = (short)aInfo->fGridY;
					point = g_0090b734->dc_ConvertSquareToLocation(square);
					found = true;
				}
				if (found)
				{
					tCommandDestination command(point, false, 10);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, &command);
					// MATCH-ONLY: the local decides which of the two globals the compiler keeps in a register.
					fn_0043249c_owner *net = (fn_0043249c_owner *)&gNetControl;
					if (net->fn_0043249c(g_008e1060.fn_0042370f(ship->fID)))
					{
						ship->field_90c = point;
						((vfunction33_result *)ship)->fn_004102a0(aInfo->fInt32[1]);
					}
					else
					{
						tNetMsg_kSetFinalDestination msg;
						msg.fField4 = aInfo->fInt32[1];
						msg.fField8 = ship->fID;
						msg.fFieldC = point;
						gNetControl.mQueueMsg(&msg, 0x4d, g_008e1060.fn_0042370f(msg.fField8), -1, -1.0);
					}
				}
			}
			break;
		case 0x1000:
			switch (aInfo->fInt32[0])
			{
			case 0:
				g_p0090bed4->fn_0052310b(aInfo->fShipEntityID, aInfo->fInt32[2], aInfo->fInt32[1]);
				// falls through
			case 1:
				{
					tCommandClearCurrentOrders command(0);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 2:
				{
					tCommandDisengage command(aInfo->fInt32[2], aInfo->fInt32[1]);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 3:
				{
					tPoint3 points[10];
					const tMapPoint *squares = (const tMapPoint *)aInfo->fTextPtr;
					for (int i = 0; i < aInfo->fInt32[2]; i++)
					{
						tMapPoint from = squares[i];
						square.x = from.x - 1;
						square.y = from.y - 1;
						points[i] = g_0090b734->dc_ConvertSquareToLocation(square);
					}
					aInfo->fFloat[0] *= 10.0f;
					tCommandHelmPatrol command(aInfo->fInt32[1], aInfo->fFloat[0],(unsigned char)aInfo->fInt32[2], points);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 4:
				{
					aInfo->fFloat[0] *= 10.0f;
					aInfo->fFloat[1] *= 10.0f;
					tCommandHelmDefendEntity command(aInfo->fInt32[1], aInfo->fInt32[2], aInfo->fFloat[0], aInfo->fFloat[1]);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 5:
				{
					square.x = (short)aInfo->fGridX;
					square.y = (short)aInfo->fGridY;
					point = g_0090b734->dc_ConvertSquareToLocation(square);
					tCommandHelmMoveObject command(aInfo->fInt32[1], aInfo->fInt32[2], point);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
					((vfunction33_result *)ship)->fn_004102a0(aInfo->fInt32[3]);
				}
				break;
			case 6:
				{
					tCommandHelmFollowEntity command(aInfo->fInt32[2], aInfo->fInt32[1]);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 7:
				{
					tCommandHelmFireProbe command(aInfo->fInt32[1], aInfo->fInt32[2]);
					((tObject_00522c00 *)g_p0090bed4)->fn_00522c00(ship, (tCommandDestination *)&command);
				}
				break;
			case 8:
				{
					tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235a7(aInfo->fShipEntityID);
					if (captain)
						(captain->*(fn_0052ecf4_officer)&tAICaptain::fn_0051f153)(aInfo->fInt32[1], (char)aInfo->fInt32[2]);
				}
				break;
			case 9:
				{
					tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235a7(aInfo->fShipEntityID);
					if (captain)
						(captain->*(fn_0052ecf4_cloak)&tAICaptain::fn_0051f16e)((char)aInfo->fInt32[1]);
				}
				break;
			}
			break;
		case 0x4000:
			if (gNetControl.fn_004317c3())
			{
				if (aInfo->fInt32[0] == -1)
				{
					tNetMsg_kSetShipPlayerControlled msg;
					msg.fField4 = aInfo->fShipEntityID;
					int player = g_008e1060.fn_0042370f(msg.fField4);
					gNetControl.mQueueMsg(&msg, 0x52, player, -1, 0.0);
				}
				else if (aInfo->fInt32[0] == 0)
					ship->vfunction17();
				else
					ship->vfunction16();
			}
			break;
		case 0x8000:
			if (aInfo->fInt32[0] == -1)
				ship->field_8b8 = aInfo->fFloat[0] * 10.0;
			else
				fn_005307d9(ship, aInfo->fFloat[0]);
			break;
		case 1:
			{
				tPoint3 target;
				float radius = 0.0f;
				if (aInfo->fInt32[0] == 0x100)
				{
					tEntity *other = (tEntity *)g_008e1060.fn_0042496f(aInfo->fInt32[1]);
					if (other)
					{
						target = other->fCurrPos;
						radius = other->vfunction14();
					}
				}
				else if (aInfo->fInt32[0] == 0x80)
				{
					if (aInfo->fGridX == -1)
					{
						square = g_0090b734->dc_FindObject(tMapObjectType((eMapObjectType)aInfo->fInt32[1], aInfo->fInt32[2], (eMapObjectType)aInfo->fInt32[1], ""));
						target = g_0090b734->dc_ConvertSquareToLocation(square);
					}
					else
					{
						square.x = (short)aInfo->fGridX;
						square.y = (short)aInfo->fGridY;
						target = g_0090b734->dc_ConvertSquareToLocation(square);
					}
					radius = fn_00530736(&target);
				}
				aInfo->fFloat[0] = fn_005307a0(ship->fCurrPos, ship->vfunction14(), target, radius);
			}
			break;
		case 0x200000:
			{
				gObject_0096ed60.fn_0052ccf9()->m_14f0 = ship->fID;
				tString text(aInfo->fTextPtr);
				ship->vfunction43(gObject_0096ed60.fn_0052ce67(&text)->mCharStr());
			}
			break;
		case 0x8000000:
			if (aInfo->fInt32[0] == 0)
			{
				if (aInfo->fInt32[1])
					ship->fProperties |= 2;
				else
					ship->fProperties &= ~2;
				tNetMsg_kShipTargetable msg;
				msg.field_4 = (char)aInfo->fInt32[1];
				gNetControl.mQueueMsg(&msg, 0x3e, ship->fID, -1.0);
			}
			else
			{
				if (aInfo->fInt32[1])
					ship->fProperties |= 0x10;
				else
					ship->fProperties &= ~0x10;
				tNetMsg_kShipCanTarget msg;
				msg.field_4 = (char)aInfo->fInt32[1];
				gNetControl.mQueueMsg(&msg, 0x3f, ship->fID, -1.0);
			}
			break;
		case 0x4000000:
			if (aInfo->fInt32[0] != 3 && aInfo->fInt32[0] != 4)
			{
				if (aInfo->fInt32[0] == 0)
				{
					tShipSystemManager *systems = ((tShipSystems *)ship->field_ad4)->vfunction53();
					if (systems)
					{
						int system = aInfo->fInt32[2];
						switch (aInfo->fInt32[1])
						{
						case 0:
							((tNetMsg_kDamageORHealSystem *)systems)->fn_00442eb5(system, aInfo->fInt32[3]);
							break;
						case 1:
							((tNetMsg_kDamageORHealSystem *)systems)->fn_00442f28(system, aInfo->fInt32[3]);
							break;
						case 2:
							((tNetMsg_kSetPercentage *)systems)->fn_00442f95(system, aInfo->fFloat[0], (unsigned char)aInfo->fInt32[3]);
							break;
						case 3:
							((tNetMsg_kSetPercentage *)systems)->fn_0044300f(system, aInfo->fFloat[0], (unsigned char)aInfo->fInt32[3]);
							break;
						case 4:
							((tNetMsg_kGetHealthOfSystem *)systems)->fn_00443089(system);
							break;
						case 5:
							((tNetMsg_kGetHealthOfSystem *)systems)->fn_004430f9(system);
							break;
						case 6:
							(((tNetMsg_kGetPercentAtMark_Trigger *)systems)->*(fn_0052ecf4_percentMark)&tNetMsg_kGetPercentAtMark_Trigger::fn_00443169)(system, aInfo->fFloat[0], (unsigned char)aInfo->fInt32[3]);
							break;
						case 7:
							((tNetMsg_kClearPreviousTrigger *)systems)->fn_004431d9(system);
							break;
						}
					}
				}
				else if (aInfo->fInt32[0] == 1 || aInfo->fInt32[0] == 2)
				{
					tTacticalStoresManager *stores = ((tShipSystems *)ship->field_ad4)->vfunction54();
					bool missiles = aInfo->fInt32[0] == 2;
					if (stores)
					{
						int item;
						int missile;
						if (!missiles)
							item = aInfo->fInt32[2];
						else
							missile = aInfo->fInt32[2];
						switch (aInfo->fInt32[1])
						{
						case 0:
							if (!missiles)
								((tNetMsg_kRemoveItemFromStores *)stores)->fn_00441f67(item, 0, aInfo->fInt32[3]);
							else
								((tNetMsg_kRemoveItemFromStores *)stores)->fn_00441f67(6, missile, aInfo->fInt32[3]);
							break;
						case 1:
							if (!missiles)
								((tNetMsg_kAddItemToStores *)stores)->fn_00441ff0(item, aInfo->fInt32[3], aInfo->fInt32[4]);
							else
								((tNetMsg_kAddItemToStores *)stores)->fn_00441ff0(6, missile, aInfo->fInt32[3]);
							break;
						case 2:
							if (!missiles)
								((tNetMsg_kSetItemInStores *)stores)->fn_00442079(item, aInfo->fInt32[3], aInfo->fInt32[4]);
							else
								((tNetMsg_kSetItemInStores *)stores)->fn_00442079(6, missile, aInfo->fInt32[3]);
							break;
						case 3:
							if (!missiles)
								((tNetMsg_kGetItemAmountFromStores *)stores)->fn_00442102(item, 0, 0);
							else
								((tNetMsg_kGetItemAmountFromStores *)stores)->fn_00442102(6, missile, 1);
							break;
						case 4:
							if (!missiles)
								((tNetMsg_kGetItemAmountFromStores *)stores)->fn_00442185(item, 0, 0);
							else
								((tNetMsg_kGetItemAmountFromStores *)stores)->fn_00442185(6, missile, 1);
							break;
						case 5:
							if (!missiles)
							{
								(((tNetMsg_kGetItemAmountFromStoresAtMark *)stores)->*(fn_0052ecf4_itemMark)&tNetMsg_kGetItemAmountFromStoresAtMark::fn_00442208)(item, 0, aInfo->fFloat[0], (unsigned char)aInfo->fInt32[3]);
							}
							else
							{
								// MATCH-ONLY: the local keeps the compiler from joining the loads of the two branches.
								float mark = aInfo->fFloat[0];
								(((tNetMsg_kGetItemAmountFromStoresAtMark *)stores)->*(fn_0052ecf4_itemMark)&tNetMsg_kGetItemAmountFromStoresAtMark::fn_00442208)(6, missile, mark, (unsigned char)aInfo->fInt32[3]);
							}
							break;
						case 6:
							if (!missiles)
								((tNetMsg_kClearPreviousStoresTrigger *)stores)->fn_004422a5(item, 0);
							else
								((tNetMsg_kClearPreviousStoresTrigger *)stores)->fn_004422a5(6, missile);
							break;
						}
					}
				}
			}
			else
			{
				if (((tShipSystems *)ship->field_ad4)->vfunction54())
				{
					tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
					if (bay)
					{
						if (aInfo->fInt32[0] == 3)
							bay->vfunction123(aInfo->fInt32[1]);
						else if (aInfo->fInt32[0] == 4)
						{
							for (int i = 0; i < aInfo->fInt32[1]; i++)
							{
								bay->vfunction131(i, aInfo->fInt32[2]);
								bay->vfunction132(i, aInfo->fInt32[2]);
								bay->vfunction111(i, 0);
								bay->vfunction113(i, aInfo->fTextPtr);
							}
						}
					}
				}
			}
			break;
		case 0x2000000:
			aInfo->fInt32[2] = 0;
			if (((tObject_0042496f *)ship)->field_0xad4)
			{
				tOfficerSystem *officer = 0;
				if (aInfo->fInt32[0] == 1)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction77();
				if (aInfo->fInt32[0] == 0)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction79();
				if (aInfo->fInt32[0] == 5)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction78();
				if (aInfo->fInt32[0] == 4)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction80();
				if (aInfo->fInt32[0] == 3)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction81();
				if (aInfo->fInt32[0] == 2)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction83();
				if (aInfo->fInt32[0] == 6)
					officer = (tOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction82();
				if (officer)
				{
					if (aInfo->fInt32[1] == 0)
						aInfo->fInt32[2] = officer->vfunction101();
					else if (aInfo->fInt32[1] == 6)
						officer->vfunction105(aInfo->fText);
					else
						officer->vfunction100(aInfo->fInt32[1]);
				}
			}
			break;
		case 0x400000:
			aInfo->fFloat[0] = 100.0 - ship->vfunction24() * 100.0;
			break;
		case 0x100000:
			aInfo->fInt32[0] = ship->vfunction12();
			break;
		case 0x80000:
			aInfo->fTextPtr = ship->field_87d;
			break;
		case 0x80000000:
			switch (aInfo->fInt32[0])
			{
			case 1:
				gNetControl.mQueueMsg(0, 0x40, ship->fID, -1.0);
				break;
			case 0x80:
				aInfo->fInt32[1] = (int)(ship->vfunction63() * 0.1f);
				break;
			case 0x100:
				if (aInfo->fFloat[0] > ship->fn_inline_8b8())
					ship->field_8b8 = aInfo->fFloat[0] * 10.0;
				fn_005307d9(ship, aInfo->fFloat[0]);
				ship->field_8a4 = aInfo->fFloat[0] * 10.0;
				break;
			}
			break;
		}
	}
}
