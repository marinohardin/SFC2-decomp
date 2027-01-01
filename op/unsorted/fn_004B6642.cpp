// Unit:      unsorted/fn_004B6642.cpp
// Functions: 0x004b6642 to 0x004b6f40, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "dmp3d/common/texBmp.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_0046aa46_view.h"
#include "unsorted/fn_00919f00_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tApplication.h"
#include "unsorted/tBmpSurf.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tHUDText_Base.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tTexMgrBmp.h"
#define TEXBMPZIP_OUT_OF_LINE_CTOR
#define TEXBMP_OUT_OF_LINE_DTOR
#include "unsorted/tTexBmpZip.h"

extern "C" int atexit(void (*func)(void));

// The destructor wrapper of the global bitmap below, registered at exit by 0x004b6692.
void fn_004b669e();

// Frees the sprite's image (slot 2).
// FUNCTION: STARFLEETOP 0x004b6642
void fn_00919f00_object::fn_004b6642()
{
	tGLSprite *sprite = &field_00;
	sprite->mDone();
}

class tZipInfoMgr;
extern tZipInfoMgr g_008e0678;

// HYPOTHESIS: the name of the global bitmap is not known.
// FUNCTION: STARFLEETOP 0x004b665e
tTexBmpZip g_00919db8 = &g_008e0678;

// FUNCTION: STARFLEETOP 0x004b666e
tTexBmpZip::tTexBmpZip( tZipInfoMgr *zipInfoMgr )
{
	field_144 = zipInfoMgr;
}

// FUNCTION: STARFLEETOP 0x004b6692
void fn_004b6692()
{
	atexit(fn_004b669e);
}

#pragma inline_depth( 0 )	// MATCH-ONLY: keeps the call, with the body in view below
// HYPOTHESIS: written as a function, as the registration above is; it destroys the bitmap's base.
// FUNCTION: STARFLEETOP 0x004b669e
void fn_004b669e()
{
	g_00919db8.tTexBmp::~tTexBmp();
}
#pragma inline_depth()

class fn_0040163a_Object;
int __fastcall fn_0040163a( fn_0040163a_Object *object );	// a surface's width
int __fastcall fn_0040164c( fn_0040163a_Object *object );	// and its height

extern tEntityMgr g_008e1060;
extern int g_009186bc;
extern tHUDText_Base *g_00968d38;
extern tHUDText_Base *g_00968d3c;
extern tScrollText_Base *g_00969088;
extern tScrollText_Base *g_0096908c;
extern bool g_b0090e004;
// The mock interface's bitmap, and whether it is loaded.
// g_00919db8 is defined above.
extern bool g_b00919fc4;
// The "Debug" settings NetTraffic, NetTime and MarinesDisplay, negative until they are read.
extern int g_008533ec;
extern int g_008533f0;
extern int g_008533f4;
extern const tGLRgbQuad g_007a1688;
// The colour of the marked entity's rectangle and the one of its label.
extern int g_00919f78;
extern unsigned char g_009186c4;

void fn_004b70ac(fn_004b70ac_Surface *surface, int color, RECT *rect);
void fn_004b6f40(tEntity *entity, tString &name);

// HYPOTHESIS: inline helpers for a rectangle, as in unsorted/fn_004B8000.cpp.
static inline int InlineWidth(const RECT &rect)
{
	int width = rect.right - rect.left;
	return width >= 0 ? width : 0;
}

static inline void InlineOffset(RECT &rect, int x, int y)
{
	rect.left += x;
	rect.right += x;
	rect.top += y;
	rect.bottom += y;
}

namespace tState_Namespace_Tactical
{

// Draws the state's interface; the argument is the surface.
// FUNCTION: STARFLEETOP 0x004b66a8
void tState_Tactical::vfunction6(int param_1)
{
	tGLSurface *surface = (tGLSurface *)param_1;
	tView3D *view = (tView3D *)fn_0046aa46();
	if (!view || !(view->mGetCaps() & 0x20))
		fn_004b723e(surface);
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	if (player && g_009186bc > 0) {
		g_00968d3c->vfunction5(surface);
		g_00968d38->vfunction5(surface);
	}
	g_0096908c->vfunction9(surface);
	g_00969088->vfunction9(surface);
	if (!field_240) {
		field_240 = 1;
		g_00919f00.fn_004b64b4(surface);
	}
	fn_004b7430(surface);
	fn_004b85f1(surface);
	if (g_b0090e004) {
		if (!g_b00919fc4) {
			g_00919db8.mInit("assets/bitmaps/ui/MockInterface.bmp");
			g_b00919fc4 = true;
		}
		tBmpSurf frame(g_00919db8);
		int topRight = fn_0040163a((fn_0040163a_Object *)surface) - 1;
		tGLRectI topRect = { 0, 0, topRight, 0x2c };
		tGLRectI leftRect = { 0, 0x2c, 0xf4, 0x2d3 };
		int bottom = fn_0040164c((fn_0040163a_Object *)surface) - 1;
		int right = fn_0040163a((fn_0040163a_Object *)surface) - 1;
		tGLRectI bottomRect = { 0, 0x2d4, right, bottom };
		surface->mCopyBits(topRect, &frame, 0, 0);
		surface->mCopyBits(leftRect, &frame, 0, 0x2c);
		surface->mCopyBits(bottomRect, &frame, 0, 0x2d4);
	}
	if (g_008533ec < 0)
		g_008533ec = g_p008cc580->vfunction5("Debug", "NetTraffic", 0);
	if (g_008533ec > 0)
		fn_004b8115(surface, g_008533ec);
	if (g_008533f0 < 0)
		g_008533f0 = g_p008cc580->vfunction5("Debug", "NetTime", 0);
	if (g_008533f0 > 0)
		fn_004b94e3(surface, g_008533f0);
	if (g_008533f4 < 0)
		g_008533f4 = g_p008cc580->vfunction5("Debug", "MarinesDisplay", 0);
	if (g_008533f4) {
		tGLDC dc;
		dc.mSetSurface(surface);
		dc.mSetTextAlign(10);
		dc.mSetFgColor(g_007a1688);
		int count = 0;
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_004249c0(g_008e1060.mFindID(player->vfunction12()));
		if (ship) {
			fn_004a9803_Object *system = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction84();
			if (system)
				count = system->fn_004380e2(1);
		}
		char text[50];
		sprintf(text, "Marines = %d", count);
		RECT rect;
		fn_004b7161(text, &rect);
		rect.left += 0xdc;
		rect.right += 0xdc;
		rect.top += 0x244;
		rect.bottom += 0x244;
		fn_004b71af((int *)&rect);
		dc.mTextOut(rect.left, rect.top, text, -1, 1);
	}
	fn_004b69d7(surface);
}

// Marks the entity under the mouse: its rectangle, and below it the owner's and the entity's
// name, the distance to it from the player's ship and its speed.
// FUNCTION: STARFLEETOP 0x004b69d7
void tState_Tactical::fn_004b69d7(tGLSurface *surface)
{
	tView3D *view = (tView3D *)fn_0046aa46();
	int *hit = fn_004ad878();
	if (!hit)
		return;
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	tEntity *entity = g_008e1060.mFindID(hit[6]);
	if (!entity)
		return;
	if (player && player->vfunction12() == hit[6])
		return;
	if (!(entity->fProperties & 2) || player == entity)
		return;
	if (!view || !(view->mGetCaps() & 0x20))
		fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f78, (RECT *)hit);
	int center = (InlineWidth(*(RECT *)hit) >> 1) + hit[0];
	tGLDC dc;
	dc.mSetSurface(surface);
	dc.mFont().mSetFont((eTypeface)0xcb, (eFontStyle)1, (ePointSize)10);
	dc.mEnableOpaqueBkgnd(0);
	dc.mSetTextAlign(0);
	tEntity *own = fn_004b720d();
	if (!own)
		return;
	tPoint3 pos = own->fCurrPos;
	float radius = own->vfunction14();
	float distance = (entity->fCurrPos - pos).mLength();
	float speed = 0.0f;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
	if (physical)
		speed = physical->vfunction63() * 0.1f;
	distance = distance - entity->vfunction14() - radius;
	if (distance < 0.0f)
		distance = 0.0f;
	distance *= 0.1f;
	tString name;
	tEntity *ship = g_008e1060.fn_004249c0(entity);
	char buffer[128] = "";
	if (ship) {
		fn_004b6f40(ship, name);
		c_0043127f_node *node = NULL;
		if (gObject_0092deb4->vfunction57())
			node = gNetControl.fn_004314f5(g_008e1060.fn_0042370f(entity->fID));
		tString full;
		char *playerName;
		// MATCH-ONLY: the two branches end alike, here and below; VC6 merges them, but counts the
		// uses of the strings in both when it orders the frame.
		if (node && node->field_70 == physical->fTeam
			&& (playerName = node->field_4) != NULL && strlen(playerName) > 0) {
			full = playerName;
			{
				tStringGroupTag *tags = new tStringGroupTag("HUDText");
				tString separator;
				if (tags) {
					separator = tags->mGetString(8);
					delete tags;
				}
				full = full + separator;
			}
			full = full + name;
		} else {
			full = full + name;
		}
		full.mCopyCharStr(buffer, 127);
	}
	char number[128];
	number[0] = 0;
	tString text = "";
	tString value = "";
	tString unit = "";
	if (speed != 0.0f) {
		text = buffer;
		sprintf(number, " %.2f, ", distance);
		value = number;
		text = text + value;
		tStringGroupTag *tags = new tStringGroupTag("HUDText");
		if (tags) {
			unit = tags->mGetString(0);
			delete tags;
		}
		text = text + unit;
		sprintf(number, " %.1f", speed);
		value = number;
		text = text + value;
	} else {
		text = buffer;
		sprintf(number, " %.2f ", distance);
		value = number;
		text = text + value;
	}
	dc.mSetFgColor((const tGLRgbQuad &)g_009186c4);
	RECT rect;
	fn_004b7161(text.mCharStr(), &rect);
	int half = InlineWidth(rect) >> 1;
	InlineOffset(rect, center - half, hit[3] + 1);
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text.mCharStr(), -1, 1);
}

}	// namespace tState_Namespace_Tactical

// Finds the name to show for an entity: its own one if it has one, else the one its hull or
// kind has in the string tables. Leaves it empty for a ship whose slot 69 is above 12.
// HYPOTHESIS: the parameter types; the first is only used as an entity, the second only assigned to.
// FUNCTION: STARFLEETOP 0x004b6f40
void fn_004b6f40(tEntity *entity, tString &name)
{
	name = "";
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
	if (ship) {
		if (ship->fClassification & 0x208) {
			char *text = ship->vfunction42();
			if (text && *text) {
				name = text;
			} else {
				tStringGroupTag *tags = new tStringGroupTag("HullName");
				if (tags) {
					name = tags->mGetString(ship->field_870);
					delete tags;
				}
			}
		} else {
			int kind = ship->vfunction70();
			if (kind <= 1) {
				char *text = ship->vfunction42();
				if (text && *text)
					name = text;
				else
					name = ship->field_87d;
			} else if (kind <= 9) {
				name = ship->field_87d;
			} else if (kind <= 12) {
				tStringGroupTag *tags = new tStringGroupTag("HullName");
				if (tags) {
					name = tags->mGetString(ship->field_870);
					delete tags;
				}
			}
		}
	} else {
		char *text = ((tPhysicalEntity *)entity)->vfunction42();
		if (text && *text) {
			name = text;
		} else {
			tStringGroupTag *tags = new tStringGroupTag("AsteroidName");
			if (tags) {
				if (entity->vfunction18() == 3)
					name = tags->mGetString(0);
				else
					name = tags->mGetString(1);
				delete tags;
			}
		}
	}
}

// MATCH-ONLY: the base's destructor as unsorted/tTexBmpZip.h claims it (0x004b6637), after every caller: the
// deleting destructor (0x004b65f9), which VC6 emits here too, expands it.
inline tTexBmp::~tTexBmp()
{
	mDone();
}
