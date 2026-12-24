// Unit:      unsorted/fn_0052E000.cpp
// Functions: 0x0052e000 to 0x0052ecf4, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>
#include <string>
#include "Tiger/tstring.h"

#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0052db22_elem.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "Common/Crypto/CRC32.h"
#include "unsorted/fn_0053106a_owner.h"
#include "unsorted/fn_00531079_target.h"
#include "unsorted/tObject_0096ed60.h"






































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
void fn_0052ea12();
void fn_0052ecf4();
void fn_005309cd();
void fn_00531022();
void __stdcall fn_0053080e(int aPlayer, const char *aText, int a3, int a4);

// HYPOTHESIS: the holder of a script library (its "ScriptEntry" result and module handle); the
// name is unknown. 0x00531306 and 0x0052e64c appear to use the same object.
class fn_0052e3a5_owner
{
public:
	fn_0052e3a5_owner(int a1);
	~fn_0052e3a5_owner();
	void fn_0052e3a5();
	int fn_0052e3e7(const char *aName);
	int fn_0052e41e(const char *aName);
	void fn_00531350();

	void *	m_00;	// a fn_00531079_target
	HMODULE	m_04;
	tString	m_08;
	tString	m_30;
	bool	m_58;
	fn_00529e49_owner	m_5c;
	char	m_18c;
	tCRC32 *	m_190;
	int32u	m_194;	// the CRC of the library's file
	int	m_198;
};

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
		*(std::string *)m_5c.m_04 = m_30.mCharStr();
		bool ready = ((fn_00531079_target *)m_00)->v11(g_007b04f0);
		if (!ready) {
			result = 3;
			m_58 = 0;
		}
	}
	return result;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052e645_owner
{
public:
	int fn_0052e645();

	char	pad00[0x194];
	int	m_194;
};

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

class fn_0052e64c_owner
{
public:
	void fn_0052e64c(fn_0052e64c_elem * a1);

	fn_0052e64c_object *	m_00;
	char	pad04[0x2c];
	tString	m_30;
	char	pad58[0x48];
	int	m_a0;
};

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
