// Unit:      unsorted/tFx_Base.cpp
// Functions: 0x004ecd72 to 0x004ed256, 11 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

#define tState_Tactical_0092f478_constructor
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tProbeHead.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

extern fn_0092f478_object g_0092f478;
extern tMatrix gMatrix_0092f5b8;

void fn_00509a9a();
void fn_00509dff();
void fn_005d80e0(void *);
// MATCH-ONLY: these three calls pass nothing, while the symbol table gives 0x005d80e0 one argument.
// HYPOTHESIS: an empty function that several originals were folded into.
typedef void (*fn_005d80e0_NoArg)();

extern tFx_Base *g_0092f470;
extern long g_0092f5fc[7];
extern float g_0092f618;
extern float g_0092f61c;
extern double g_00c7c148;

// HYPOTHESIS: the effects' textures: a file name and the two values 0x004ece80 loads it with.
struct fn_004ece00_Entry
{
	const char *m_00;
	char m_04;
	long m_08;
};

extern const fn_004ece00_Entry g_007a9818[7];

long fn_004ece80(const char *, char, long);
void fn_00509970();
void fn_00509df5();
float frand();

// HYPOTHESIS: a matrix with an empty destructor: the original registers one at exit for this
// global and none for the three after it. The names are not known.
struct g_0092f620_Matrix : public tMatrix
{
	~g_0092f620_Matrix()	{}
};
// FUNCTION: STARFLEETOP 0x004eccfb
// FUNCTION: STARFLEETOP 0x004ecd0c
g_0092f620_Matrix g_0092f620;

// HYPOTHESIS: the camera matrix.
// FUNCTION: STARFLEETOP 0x004ecd23
tMatrix gMatrix_0092f5b8;

// HYPOTHESIS: a global tMatrix at 0x0092f570; its name is not known.
// FUNCTION: STARFLEETOP 0x004ecd3a
tMatrix g_0092f570;

// HYPOTHESIS: a global tMatrix at 0x0092f528; its name is not known.
// FUNCTION: STARFLEETOP 0x004ecd51
tMatrix gMatrix_0092f528;

// FUNCTION: STARFLEETOP 0x004ecd68
fn_0092f478_object g_0092f478;

// FUNCTION: STARFLEETOP 0x004ecd72
tFx_Base::tFx_Base()
{
	field_0e = 0;
	field_10 = 1.0f;
	field_14.mSet(0.0f, 0.0f, 0.0f);
	field_0d = 0;
	field_08 = 0;
	field_04 = g_0092f470;
	if (field_04)
		field_04->field_08 = this;
	g_0092f470 = this;
	field_0c = 0;
}

// Slot 11: the base ignores the two points and the value.
// FUNCTION: STARFLEETOP 0x004ecdb2
void tFx_Base::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
}

// FUNCTION: STARFLEETOP 0x004ecdba
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tFx_Base* tFx_Base::scalar_deleting_destructor( unsigned char flags )
{
	this->tFx_Base::~tFx_Base();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x004ecdd6
tFx_Base::~tFx_Base()
{
	if (field_04)
		field_04->field_08 = field_08;
	if (field_08)
		field_08->field_04 = field_04;
	else
		g_0092f470 = field_04;
}

// FUNCTION: STARFLEETOP 0x004ece00
bool fn_004ece00()
{
	static tObject_0040ce21 report("Holy Frijoles");
	for (int i = 0; i < 7; i++)
		g_0092f5fc[i] = fn_004ece80(g_007a9818[i].m_00, g_007a9818[i].m_04, g_007a9818[i].m_08);
	g_0092f618 = 0.0f;
	g_0092f61c = g_00c7c148 * 1e-06;
	fn_00509970();
	fn_00509df5();
	return true;
}

// Loads a texture by name, trying each file type in turn.
// FUNCTION: STARFLEETOP 0x004ece80
long fn_004ece80(const char *name, char param_2, long param_3)
{
	const char *types[2] = { "bmp", "pcx" };
	char path[260];
	long handle;
	for (int i = 0; i < 2; i++)
	{
		sprintf(path, "assets/textures/%s.%s", name, types[i]);
		handle = g_008cc620->vfunction2(path, 1, param_2, param_3);
		if (handle != 0)
			break;
	}
	return handle;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ecee2 _$E19

// FUNCTION: STARFLEETOP 0x004ecee3
void fn_004ecee3()
{
	static tObject_0040ce21 report("Not-So-Holy Beans");
	fn_00509a9a();
	fn_00509dff();
	tFx_Base *next;
	for (tFx_Base *fx = g_0092f470; fx != 0; fx = next) {
		next = fx->field_04;
		fx->vfunction4();
	}
	((fn_005d80e0_NoArg)fn_005d80e0)();
	((fn_005d80e0_NoArg)fn_005d80e0)();
	((fn_005d80e0_NoArg)fn_005d80e0)();
	for (int i = 0; i < 7; i++) {
		long handle = g_0092f5fc[i];
		if (handle != 0) {
			g_0092f5fc[i] = 0;
			g_008cc620->vfunction1(handle);
		}
	}
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ecf66 _$E21

// Advances the effects' clock and keeps the step since the last call.
// FUNCTION: STARFLEETOP 0x004ecf67
void fn_004ecf67()
{
	static tObject_0040ce21 report("The musical fruit");
	float now = g_00c7c148 * 1e-06;
	g_0092f618 = now - g_0092f61c;
	g_0092f61c = now;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ecfb2 _$E23

// FUNCTION: STARFLEETOP 0x004ecfb3
void fn_004ecfb3(tView3D *view)
{
	gMatrix_0092f5b8 = view->mGetCameraMtx();

	tFx_Base *fx;
	for (fx = g_0092f470; fx != 0; fx = fx->field_04) {
		if (!fx->field_0c) {
			fx->vfunction13();
		}
	}
	tFx_Base *next;
	for (fx = g_0092f470; fx != 0; fx = next) {
		next = fx->field_04;
		if (fx->field_0c) {
			fx->vfunction4();
		}
	}

	unsigned char depth = (view->mGetCaps() >> 4) & 1;
	if (depth) {
		view->mEnableZTest(1);
		view->mEnableZWrite(0);
	} else {
		view->mEnableZWriteAndTest(0);
	}

	for (fx = g_0092f470; fx != 0; fx = fx->field_04) {
		if (!fx->field_0e || !fx->vfunction9() ||
			g_0092f478.fn_004aff50(fx->field_14, fx->field_10)) {
			fx->vfunction2(view);
		}
	}

	if (depth) {
		view->mEnableZWrite(1);
	} else {
		view->mEnableZWriteAndTest(0);
	}
}

// Draws the cell as a square that faces the camera and flickers.
// HYPOTHESIS: slots 6 and 7 (the half width and the position) are called through tProbeHead: the
// base does not declare them, because tProbeCell's claimed overrides carry other names.
// FUNCTION: STARFLEETOP 0x004ed0a6
void tProbeHeadBase::vfunction0(void *a)
{
	tView3D *view = (tView3D *)a;
	m18 += (1.0 - frand() * 2.0) * m1c;
	m18 = __max(m20, __min(1.0f, m18));
	view->mVtxColor(m0c * m18, m10 * m18, m14 * m18);

	tPoint3 pos;
	gMatrix_0092f5b8.mTransform(pos, *(const tPoint3 *)((tProbeHead *)this)->vfunction8());
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		float size = ((tProbeHead *)this)->vfunction7();
		tPoint3 corner(pos.x - size, pos.y + size, pos.z);
		tPoint3 p0 = corner;
		corner.y = pos.y - size;
		tPoint3 p1 = corner;
		corner.x = pos.x + size;
		tPoint3 p2 = corner;
		corner.y = pos.y + size;
		tPoint3 p3 = corner;
		view->mVtxTexCoord(m24, m28);
		view->mVtxCoord(p0);
		view->mVtxTexCoord(m2c, m28);
		view->mVtxCoord(p1);
		view->mVtxTexCoord(m2c, m30);
		view->mVtxCoord(p2);
		view->mVtxTexCoord(m24, m30);
		view->mVtxCoord(p3);
		view->mEndPrimitive();
	}
}

extern tMatrix gMatrix_0092f620;

// FUNCTION: STARFLEETOP 0x004ed256
void tFx_Base::vfunction3(void *a)
{
	tView3D *view = (tView3D *)a;
	view->mSetCameraMtx(gMatrix_0092f620);
	view->mSetModelMtx(gMatrix_0092f620);

	tPoint3 centre = field_14;
	gMatrix_0092f5b8.mTransform(centre);
	view->mPrimitiveTexID(0);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)3);
	for (int i = 0; i < 32; i++)
	{
		float angle = i * (1.0f / 32) * 6.2831854;	// the exe's double: two pi to seven places
		float c = cos(angle);
		float s = sin(angle);
		view->mVtxCoord(c * field_10 + centre.x, s * field_10 + centre.y, centre.z);
	}
	view->mEndPrimitive();
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
