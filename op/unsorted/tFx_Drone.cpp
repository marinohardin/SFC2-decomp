// Unit:      unsorted/tFx_Drone.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_spark_members
#include "unsorted/tFx_Drone.h"

tObject_00413a8d_arg *fn_0042f39a(const char *aName);
void fn_004ef881();	// HYPOTHESIS: the signature (called with no arguments, its result unused)
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004ef0bd
tFx_Drone::tFx_Drone(int a)
{
	field_350 = fn_0042f39a("assets/models/missile/missile.mod");
	fn_004ef881();
	field_348 = -1;
	field_0e = 1;
	field_3c = true;
	field_3d = true;
	field_34c = g_0092f61c;
	switch (a)
	{
	case 0:
		field_44 = 0;
		break;
	case 1:
		field_44 = 2;
		break;
	case 3:
		field_44 = 4;
		break;
	case 5:
		field_44 = 3;
		break;
	case 2:
		field_44 = 1;
		break;
	default:
		field_44 = 1;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004ef160
// FUNCTION: STARFLEETOP 0x004ef17c
tFx_Drone::~tFx_Drone()
{
	if (field_350)
		field_350->vfunction1();
}

#include "unsorted/tApp3dBase.h"
#include "unsorted/tModel0.h"

extern const float g_007aa090;
extern const float g_007aa094;

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define gMatrix_00933960_VALUE tMatrix( \
	g_007aa090, 0.0f, 0.0f, 0.0f, \
	0.0f, 0.0f, g_007aa090, 0.0f, \
	0.0f, g_007aa094, 0.0f, 0.0f, \
	0.0f, 0.0f, 0.0f, 1.0f )
// HYPOTHESIS: the transform 0x004ef881 applies to the points of its mesh.
// FUNCTION: STARFLEETOP 0x004ef1c3
tMatrix gMatrix_00933960 = gMatrix_00933960_VALUE;

// MATCH-ONLY: a macro, for the same reason as gMatrix_00933960_VALUE.
#define g_00933720_VALUE { \
	tPoint3( 0.7767f, 0.0f, 0.3883f ), \
	tPoint3( -66.0792f, 0.0f, 11.9609f ), \
	tPoint3( 67.6325f, 0.0f, 11.9609f ), \
	tPoint3( -132.935f, 0.0f, 0.3883f ), \
	tPoint3( -82.4181f, -35.3398f, 0.3884f ), \
	tPoint3( 67.6326f, 0.0f, -11.1842f ), \
	tPoint3( 83.9715f, -35.3398f, 0.3884f ), \
	tPoint3( 42.3741f, -35.3398f, -6.812f ), \
	tPoint3( 134.4884f, 0.0f, 0.3883f ), \
	tPoint3( 0.8371f, 0.0f, -0.2848f ), \
	tPoint3( 55.2415f, 0.0f, -0.2848f ), \
	tPoint3( -55.2415f, 0.0f, -0.2848f ), \
	tPoint3( -66.0791f, 0.0f, -11.1842f ), \
	tPoint3( -0.8371f, 0.0f, -0.2848f ), \
	tPoint3( -48.9487f, 0.0f, -11.1842f ), \
	tPoint3( 48.9487f, 0.0f, -11.1842f ), \
	tPoint3( 50.6463f, 0.0f, -8.2439f ), \
	tPoint3( 42.7289f, -34.8434f, 7.6502f ), \
	tPoint3( 49.8455f, 0.0f, 11.9609f ), \
	tPoint3( -49.8455f, 0.0f, 11.9609f ), \
	tPoint3( -43.3504f, -31.8004f, 8.0266f ), \
	tPoint3( -42.0947f, -33.5572f, -7.0326f ), \
	tPoint3( -40.8207f, -35.3398f, -6.812f ), \
	tPoint3( 38.4161f, -64.0697f, 1.1651f ), \
	tPoint3( 36.7884f, -68.3473f, 0.3884f ), \
	tPoint3( -38.7872f, -62.7234f, 1.165f ), \
	tPoint3( -37.1596f, -67.001f, 0.3884f ), \
	tPoint3( 41.4732f, -36.6003f, -6.6561f ), \
	tPoint3( 28.0393f, 0.0f, 49.7305f ), \
	tPoint3( -18.1364f, -71.8446f, 32.5781f ), \
	tPoint3( 18.1364f, -71.8446f, 32.5781f ), \
	tPoint3( -28.0393f, 0.0f, 49.7305f ), \
	tPoint3( -36.2727f, -71.8446f, 1.165f ), \
	tPoint3( -28.0393f, 0.0f, -47.4004f ), \
	tPoint3( 18.1364f, -71.8447f, -30.248f ), \
	tPoint3( -18.1363f, -71.8447f, -30.248f ), \
	tPoint3( 28.0393f, 0.0f, -47.4004f ), \
	tPoint3( 36.2727f, -71.8446f, 1.1651f ), \
	tPoint3( 8.2334f, -143.6893f, 15.4258f ), \
	tPoint3( 16.4669f, -143.6893f, 1.1651f ), \
	tPoint3( -8.2334f, -143.6893f, 15.4258f ), \
	tPoint3( -16.4669f, -143.6893f, 1.1651f ), \
	tPoint3( -8.2334f, -143.6893f, -13.0957f ), \
	tPoint3( 8.2334f, -143.6893f, -13.0957f ), \
	tPoint3( 0.0f, -143.6893f, 1.1651f ), \
	tPoint3( 0.0f, 0.0f, 1.165f ), \
	tPoint3( 56.0785f, 0.0f, 1.165f ), \
	tPoint3( -56.0785f, 0.0f, 1.165f ) }
// The 48 points of the mesh 0x004ef881 builds.
// FUNCTION: STARFLEETOP 0x004ef23f
tPoint3 g_00933720[48] = g_00933720_VALUE;

extern const unsigned long g_007aa02c;
extern const tPoint2 g_007aa030;

// HYPOTHESIS: the type's name and its members; nothing claimed reads the object.
struct g_0092f8e0_Type
{
	int field_00;
	unsigned long field_04;
	float field_08;
	float field_0c;
	float field_10;
	tPoint2 field_14;

	g_0092f8e0_Type(int a, unsigned long b, float c, float d, float e, const tPoint2 *f)
	{
		field_00 = a;
		field_04 = b;
		field_08 = c;
		field_0c = d;
		field_10 = e;
		if (f)
			field_14 = *f;
	}
};

#define g_0092f8e0_VALUE g_0092f8e0_Type( 2, g_007aa02c, 0.0f, 1.0f, 0.0f, &g_007aa030 )
// HYPOTHESIS: a global at 0x0092f8e0; its use is not known.
// FUNCTION: STARFLEETOP 0x004ef837
g_0092f8e0_Type g_0092f8e0 = g_0092f8e0_VALUE;

// The mesh of 48 points and 137 triangles that 0x004ef881 builds once.
extern bool g_00933a98;
extern tMatrix gMatrix_00933960;
extern tPoint3 g_00933720[48];
extern const int g_007a99c0[411];	// three point numbers for each triangle
extern fn_0042eb52_Polygon *g_0092f904[137];
extern fn_0042ee2c_Object g_0092fb28[411];
extern fn_0042eb52_Polygon g_00932820[137];

// HYPOTHESIS: turns the points into the model's space, gives each triangle its normal and each
// corner the mean of its point's triangles' normals. The remaining difference is the register that
// walks the polygons: the original keeps the start of the polygon in it, this build start + 0x10.
// Tried without effect: the polygon as a local pointer, a reference or an array index; a counter for
// the index; other orders of the first five stores; the normal through a reference or a copy. Those
// that take &g_00932820[i] also end the loop on the polygon, where the original ends it on
// g_0092f904, so the pointer stepped once a round is right. Leaving out the store to field_04 or
// field_14 gives start + 8. Only a step the compiler cannot see as constant gave the start itself:
// polygon += j / 3 does, and folds to the same add, but then &field_08 takes ebx and j goes to the
// stack (53%). Also without effect: 40 orders of the five stores, some 20 loop forms and constant
// steps, inline setters. Reaching the fields from field_04 on through pointers to a part of the
// polygon moves the register to start + 8, 0xc or 0x18, in 384 combinations never to the start.
// Storing the normal's x, y and z one by one, each through the polygon or through a reference to
// field_08, moves it to start + 4, 8, 0xc, 0x10, 0x14 or 0x18, in 320 combinations never to the
// start: the way the fields are reached is not the cause. A next pointer and p++ at the top of the
// round give the start, but then &field_08 takes ebx and j goes to the stack, as with j / 3.
// FUNCTION: STARFLEETOP 0x004ef881
void fn_004ef881()
{
	if (g_00933a98 == true)
		return;

	int i;
	for (i = 0; i < 48; ++i)
		gMatrix_00933960.mTransform(g_00933720[i]);

	tPoint3 normals[48];
	int counts[48];
	for (i = 0; i < 48; ++i)
	{
		normals[i].mSet(0.0f, 0.0f, 0.0f);
		counts[i] = 0;
	}

	const int *index = g_007a99c0;
	fn_0042ee2c_Object *corners = g_0092fb28;
	fn_0042eb52_Polygon *polygon = g_00932820;
	for (i = 0; i < 137; ++i)
	{
		polygon->field_00 = 3;
		polygon->field_04 = 0;
		g_0092f904[i] = polygon;
		polygon->field_14 = 0;
		polygon->field_18 = corners;
		polygon->field_08 = (g_00933720[index[2]] - g_00933720[index[0]])
			% (g_00933720[index[1]] - g_00933720[index[0]]);
		polygon->field_08.mNormalize();
		for (int j = 0; j < 3; ++j)
		{
			polygon->field_18[j].field_00 = *index;
			polygon->field_18[j].field_02 = 0;
			normals[*index] += polygon->field_08;
			polygon->field_18[j].field_18 = 0.0f;
			++counts[*index++];
		}
		corners += 3;
		++polygon;
	}

	index = g_007a99c0;
	for (i = 0; i < 137; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			*(tPoint3 *)&g_00932820[i].field_18[j].field_04 = normals[*index] * (1.0f / counts[*index]);
			++index;
		}
	}
	g_00933a98 = true;
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009339b0;
extern long g_0092f5fc;
extern float g_009339ac;

extern float g_009339a8;
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each value of field_44.
extern float g_009339f8[5][4];

// FUNCTION: STARFLEETOP 0x004efa4a
void tFx_Drone::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;
	if (field_3d)
		vfunction16(view);
	if (!field_3c)
		return;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	unsigned char blend = view->mEnableGlobalBlend(0);
	unsigned int cull = view->mSetCullMode(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int winding = view->mSetWinding(7);
	unsigned char lighting = view->mEnableLighting(1);
	view->mPrimitiveTexID(0);

	// The model's axes: its direction, and two at right angles to it.
	tPoint3 dir = field_2c;
	dir.mNormalize();
	tPoint3 up(0.0f, 0.0f, 1.0f);
	tPoint3 right = up % dir;
	up = right % dir;
	right.mNormalize();
	up.mNormalize();

	tMatrix axes(
		right.x, up.x, dir.x, 0.0f,
		right.y, up.y, dir.y, 0.0f,
		right.z, up.z, dir.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	tMatrix model = axes;
	model.mRotY(-kAngle90);
	model.mTranslate(1.0f, 0.0f, 0.0f);
	model.mPostTranslate(field_20.x, field_20.y, field_20.z);
	view->mSetModelMtx(model);
	if (field_350)
		field_350->vfunction6((tObject_00413ac3_arg *)view, 0.0f, 0);

	unsigned char depthTest = (unsigned char)((view->mGetCaps() >> 4) & 1);
	if (depthTest)
	{
		view->mEnableZTest(1);
		view->mEnableZWrite(0);
	}
	else
		view->mEnableZWriteAndTest(0);
	view->mSetCullMode(0);
	view->mEnableGlobalBlend(1);
	view->mPrimitiveTexID(g_0092f5fc);
	view->mSetCameraMtx(gMatrix_009339b0);
	view->mSetModelMtx(gMatrix_009339b0);

	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_009339f8[field_44][0], g_009339f8[field_44][1]);
	view->mVtxCoord(pos.x - g_009339a8 * 0.5, pos.y + g_009339a8 * 0.5, pos.z);
	view->mVtxTexCoord(g_009339f8[field_44][2], g_009339f8[field_44][1]);
	view->mVtxCoord(pos.x + g_009339a8 * 0.5, pos.y + g_009339a8 * 0.5, pos.z);
	view->mVtxTexCoord(g_009339f8[field_44][2], g_009339f8[field_44][3]);
	view->mVtxCoord(pos.x + g_009339a8 * 0.5, pos.y - g_009339a8 * 0.5, pos.z);
	view->mVtxTexCoord(g_009339f8[field_44][0], g_009339f8[field_44][3]);
	view->mVtxCoord(pos.x - g_009339a8 * 0.5, pos.y - g_009339a8 * 0.5, pos.z);
	view->mEndPrimitive();

	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mEnableLighting(lighting);
	view->mSetWinding(winding);
	view->mSetPolygonMode(10);
	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// HYPOTHESIS: each call passes the view, two points by value, two widths, two
// brightnesses and a texture index. The caller tests the low byte of the result.
unsigned char fn_004f0044(tView3D *view, tPoint3 a, tPoint3 b, float ra, float rb,
	float alphaA, float alphaB, int kind);

// FUNCTION: STARFLEETOP 0x004efec1
void tFx_Drone::vfunction16(void *a)
{
	if (!field_3d)
		return;
	tView3D *view = (tView3D *)a;
	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_009339b0);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int cull = view->mSetCullMode(1);
	unsigned int shade = view->mSetShadeMode(5);
	view->mPrimitiveTexID(g_0092f5fc);
	view->mBeginPrimitive((ePrimitiveType)7);
	float width = g_009339ac;
	int j;
	for (int i = 0; i < 63; i = j)
	{
		float start = i * field_40 / 64.0f;
		int pos = (field_348 + i) & 63;
		int next = (pos + 1) & 63;
		j = i + 1;
		float end = j * field_40 / 64.0f;
		float w = j < 54 ? g_009339ac : (1.001f - (i - 53) * 0.1f) * g_009339ac;
		if (fn_004f0044(view, field_48[pos], field_48[next], width, w, start, end, field_44) == 1)
			width = w;
	}
	view->mEndPrimitive();
	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// HYPOTHESIS: the trail's texture coordinates (left, top, right, bottom), one set for each kind.
extern float g_00933a48[5][4];

// One piece of the trail: the four sides of a diamond-shaped tube from a to b.
// FUNCTION: STARFLEETOP 0x004f0044
unsigned char fn_004f0044(tView3D *view, tPoint3 a, tPoint3 b, float ra, float rb,
	float alphaA, float alphaB, int kind)
{
	tPoint3 dir(b.x - a.x, b.y - a.y, b.z - a.z);
	float lengthSquared = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
	if (lengthSquared == 0.0f)
		return 0;

	tPoint3 up(0.0f, 0.0f, 1.0f);
	tPoint3 side = dir % up;
	side.mNormalize();
	tPoint3 sideA = side * (ra * 0.35);
	tPoint3 sideB = side * (rb * 0.35);

	view->mVtxColor(alphaA, alphaA, alphaA);
	view->mVtxTexCoord(g_00933a48[kind][0],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x, a.y, a.z + ra);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x + sideA.x, a.y + sideA.y, a.z);
	view->mVtxColor(alphaB, alphaB, alphaB);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x + sideB.x, b.y + sideB.y, b.z);
	view->mVtxTexCoord(g_00933a48[kind][0],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x, b.y, b.z + rb);

	view->mVtxColor(alphaA, alphaA, alphaA);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x - sideA.x, a.y - sideA.y, a.z);
	view->mVtxTexCoord(g_00933a48[kind][2],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x, a.y, a.z + ra);
	view->mVtxColor(alphaB, alphaB, alphaB);
	view->mVtxTexCoord(g_00933a48[kind][2],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x, b.y, b.z + rb);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x - sideB.x, b.y - sideB.y, b.z);

	view->mVtxColor(alphaA, alphaA, alphaA);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x + sideA.x, a.y + sideA.y, a.z);
	view->mVtxTexCoord(g_00933a48[kind][2],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x, a.y, a.z - ra);
	view->mVtxColor(alphaB, alphaB, alphaB);
	view->mVtxTexCoord(g_00933a48[kind][2],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x, b.y, b.z - rb);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x + sideB.x, b.y + sideB.y, b.z);

	view->mVtxColor(alphaA, alphaA, alphaA);
	view->mVtxTexCoord(g_00933a48[kind][0],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x, a.y, a.z - ra);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaA);
	view->mVtxCoord(a.x - sideA.x, a.y - sideA.y, a.z);
	view->mVtxColor(alphaB, alphaB, alphaB);
	view->mVtxTexCoord((g_00933a48[kind][0] + g_00933a48[kind][2]) * 0.5f,
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x - sideB.x, b.y - sideB.y, b.z);
	view->mVtxTexCoord(g_00933a48[kind][0],
		g_00933a48[kind][1] + (g_00933a48[kind][3] - g_00933a48[kind][1]) * alphaB);
	view->mVtxCoord(b.x, b.y, b.z - rb);
	return 1;
}

extern float g_009339a4;
extern const float g_007a99bc;
extern void (*g_p008ac574)(float, float *);

// FUNCTION: STARFLEETOP 0x004f0760
void tFx_Drone::vfunction13()
{
	float now = g_0092f61c;
	if (!field_3c)
	{
		field_40 = now - field_34c;
		if (field_40 >= g_009339a4)
			field_3d = false;
		else
			field_40 = 1.0f - field_40 / g_009339a4;
		return;
	}

	field_40 = 1.0f;
	if (field_348 < 0)
	{
		for (int i = 0; i < 64; ++i)
			field_48[i] = field_20;
		field_34c = now;
		field_348 = 0;
	}
	else
	{
		while (now - field_34c > g_007a99bc)
		{
			field_48[field_348++] = field_20;
			field_348 &= 63;
			field_34c += g_007a99bc;
		}
	}

	field_14.mSet(0.0f, 0.0f, 0.0f);
	for (int j = 0; j < 64; ++j)
		field_14 += field_48[j];
	field_14 /= 64.0f;

	field_10 = 0.0f;
	for (int k = 0; k < 64; ++k)
	{
		tPoint3 offset = field_48[k] - field_14;
		float d = offset * offset;
		if (d > field_10)
			field_10 = d;
	}
	g_p008ac574(field_10, &field_10);
}

// FUNCTION: STARFLEETOP 0x005040b7
void tFx_Drone::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
}
