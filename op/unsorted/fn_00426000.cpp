#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: the insertion sort of the standard library's sort, instantiated for unsigned int.
// FUNCTION: STARFLEETOP 0x004260a4
void fn_004260a4(unsigned int* first, unsigned int* last)
{
	if (first == last)
		return;
	for (unsigned int* i = first + 1; i != last; ++i)
	{
		unsigned int val = *i;
		if (!(val < *first))
		{
			unsigned int* p = i;
			unsigned int* q = p - 1;
			while (val < *q)
			{
				*p = *q;
				p = q;
				--q;
			}
			*p = val;
		}
		else
		{
			unsigned int* src = i;
			unsigned int* dst = i + 1;
			while (first != src)
				*--dst = *--src;
			*first = val;
		}
	}
}

// HYPOTHESIS: the object held by the global at 0x008cc620 (also declared inside fn_00496000.cpp);
// its third virtual loads a texture by file name and returns a handle.
class fn_00426116_Loader
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual long vfunction2(const char* name, long a, long b, long c);
};

extern fn_00426116_Loader* g_008cc620;
extern char g_008f5230;
// HYPOTHESIS: the background texture handle.
extern long g_008f522c;

#include "unsorted/tEntity.h"

// FUNCTION: STARFLEETOP 0x004260fa
char __fastcall fn_004260fa(tEntity *aEntity)
{
	return aEntity->vfunction9();
}

// HYPOTHESIS: a global matrix at 0x008f51e8; its name is not known.
// FUNCTION: STARFLEETOP 0x00426104
tMatrix g_008f51e8;

// FUNCTION: STARFLEETOP 0x00426116
void fn_00426116()
{
	if (!g_008f5230)
	{
		g_008f522c = g_008cc620->vfunction2("assets/textures/skybgnd-mono.BMP", 1, 0, 0);
	}
	g_008f5230 = 1;
}

#include "unsorted/fn_00426141_Class.h"









































































float fn_0042653f(float);






















// FUNCTION: STARFLEETOP 0x00426141
fn_00426141_Class::fn_00426141_Class(fn_00426141_Game* game)
{
	m00 = game;
	fn_00426116();
	int i;
	for (i = 0; i < 6; i++)
	{
		m04[i] = 0.5f;
		m20[i] = 0.0;
		m50[i].Set(0.0f, 0.0f, 0.0f);
		m98[i] = 0;
	}
	switch (game->m86c)
	{
	case 1:
	case 9:
	case 0x18:
		ma4.Set(1.0f, 0.0f, 0.0f);
		break;
	case 0:
	case 8:
		ma4.Set(0.0f, 0.5f, 1.0f);
		break;
	case 2:
	case 10:
		ma4.Set(0.5f, 0.5f, 1.0f);
		break;
	case 3:
	case 0xb:
		ma4.Set(1.0f, 1.0f, 0.0f);
		break;
	case 4:
	case 0xc:
		ma4.Set(0.0f, 0.0f, 1.0f);
		break;
	case 5:
	case 0xd:
		ma4.Set(0.0f, 1.0f, 0.0f);
		break;
	case 6:
	case 0xe:
		ma4.Set(0.81f, 0.37f, 0.9f);
		break;
	case 7:
	case 0xf:
		ma4.Set(0.07f, 0.86f, 0.8f);
		break;
	case 0x10:
	case 0x11:
	case 0x12:
	case 0x13:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x17:
		ma4.Set(1.0f, 1.0f, 1.0f);
		break;
	default:
		ma4.Set(1.0f, 1.0f, 1.0f);
		break;
	}
	ma0 = m00->vfunction13();
	for (i = 0; i < 0x11; i++)
	{
		for (int j = 0; j < 0x21; j++)
		{
			fn_00426141_Cell tmp;
			mb0[i][j].fn_0042642c(*fn_0042636b(&tmp, i, j));
		}
	}
}

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// FUNCTION: STARFLEETOP 0x0042630b
void fn_00426141_Class::fn_0042630b()
{
	for (int i = 0; i < 6; i++)
	{
		if (m98[i])
		{
			double d = (g_00c7c148 - m20[i]) * 5e-07;
			float v = (float)d;
			m04[i] = (float)d;
			if (v > 1.0f)
				m98[i] = 0;
			else
				m04[i] = 1.0f - v;
		}
	}
}

extern "C" double sin(double);
extern "C" double cos(double);

// FUNCTION: STARFLEETOP 0x0042636b
fn_00426141_Cell* fn_00426141_Class::fn_0042636b(fn_00426141_Cell* out, int i, int j)
{
	float f = (float)j * 0.03125f;
	float a = f * 3.14159265358979323846;
	a = a + a;
	float g = (float)i * 0.0625f;
	float b = g * 3.14159265358979323846;
	float ca = (float)cos(a);
	float sa = (float)sin(a);
	float cb = (float)cos(b);
	float sb = (float)sin(b);
	fn_00426141_Cell c;
	c.m00[0] = cb * ma0;
	c.m00[1] = sb * ma0 * sa;
	c.m00[2] = sb * ma0 * ca;
	c.m00[6] = f;
	c.m00[7] = g;
	c.m00[3] = cb;
	c.m00[4] = sb * sa;
	c.m00[5] = sb * ca;
	out->fn_0042642c(c);
	return out;
}

// FUNCTION: STARFLEETOP 0x0042642c
fn_00426141_Cell& fn_00426141_Cell::fn_0042642c(const fn_00426141_Cell& other)
{
	m00[0] = other.m00[0];
	m00[1] = other.m00[1];
	m00[2] = other.m00[2];
	m00[3] = other.m00[3];
	m00[4] = other.m00[4];
	m00[5] = other.m00[5];
	m00[6] = other.m00[6];
	m00[7] = other.m00[7];
	m00[8] = other.m00[8];
	return *this;
}

// FUNCTION: STARFLEETOP 0x00426469
void fn_00426141_Class::fn_00426469(int index, tPoint3* p, fn_00426469_Vertex* v)
{
	if (p)
	{
		tPoint3 d = (*p * (ma0 + 1.0f)) - v->pos;
		float f = (v->normal * d) * 1.5f;
		v->r = (unsigned char)(fn_0042653f(f * ma4.r) * m04[index] * 255.0f);
		v->g = (unsigned char)(fn_0042653f(f * ma4.g) * m04[index] * 255.0f);
		v->b = (unsigned char)(fn_0042653f(f * ma4.b) * m04[index] * 255.0f);
		v->a = (unsigned char)(m04[index] * 255.0f);
	}
}

// FUNCTION: STARFLEETOP 0x0042653f
float fn_0042653f(float x)
{
	if (x > 1.0f)
		x = 1.0f;
	else if (x < 0.0f)
		x = 0.0f;
	return x;
}

// HYPOTHESIS: draws the sphere grid once per active entry; the eight bytes at +0x18 of a vertex
// are its texture coordinates.
// FUNCTION: STARFLEETOP 0x00426563
void fn_00426141_Class::fn_00426563(tView3D* view)
{
	for (int n = 0; n < 6; n++)
	{
		if (m98[n])
		{
			unsigned char blend = view->mEnableGlobalBlend(1);
			unsigned int cull = view->mSetCullMode(0);
			unsigned int shade = view->mSetShadeMode(5);
			tPoint3 dir = *(tPoint3*)&m50[n];
			float t = dir.y;
			dir.y = dir.z;
			dir.z = t;
			dir.mNormalize();
			if (view->mGetCaps() & 0x20)
				view->mPrimitiveTexID(g_008f522c);
			else
				view->mPrimitiveTexID(0);
			view->mSetPolygonMode(10);
			view->mBeginPrimitive((ePrimitiveType)4);
			view->mEnableZWrite(0);
			for (int i = 0; i < 16; i++)
			{
				for (int j = 0; j < 32; j++)
				{
					fn_00426469_Vertex v[4];
					((fn_00426141_Cell*)&v[0])->fn_0042642c(mb0[i][j]);
					((fn_00426141_Cell*)&v[1])->fn_0042642c(mb0[i][j + 1]);
					((fn_00426141_Cell*)&v[2])->fn_0042642c(mb0[i + 1][j]);
					((fn_00426141_Cell*)&v[3])->fn_0042642c(mb0[i + 1][j + 1]);
					fn_00426469(n, &dir, &v[0]);
					fn_00426469(n, &dir, &v[1]);
					fn_00426469(n, &dir, &v[2]);
					fn_00426469(n, &dir, &v[3]);
					if (v[0].r + v[0].g + v[0].b + v[1].r + v[1].g + v[1].b
						+ v[2].r + v[2].g + v[2].b + v[3].r + v[3].g + v[3].b != 0)
					{
						view->mVtxColor(*(tGLRgbQuad*)&v[0].b);
						view->mVtxTexCoord(*(tPoint2*)v[0].pad18);
						view->mVtxCoord(v[0].pos);
						view->mVtxColor(*(tGLRgbQuad*)&v[1].b);
						view->mVtxTexCoord(*(tPoint2*)v[1].pad18);
						view->mVtxCoord(v[1].pos);
						view->mVtxColor(*(tGLRgbQuad*)&v[2].b);
						view->mVtxTexCoord(*(tPoint2*)v[2].pad18);
						view->mVtxCoord(v[2].pos);
						view->mVtxColor(*(tGLRgbQuad*)&v[1].b);
						view->mVtxTexCoord(*(tPoint2*)v[1].pad18);
						view->mVtxCoord(v[1].pos);
						view->mVtxColor(*(tGLRgbQuad*)&v[3].b);
						view->mVtxTexCoord(*(tPoint2*)v[3].pad18);
						view->mVtxCoord(v[3].pos);
						view->mVtxColor(*(tGLRgbQuad*)&v[2].b);
						view->mVtxTexCoord(*(tPoint2*)v[2].pad18);
						view->mVtxCoord(v[2].pos);
					}
				}
			}
			view->mEndPrimitive();
			view->mEnableZWrite(1);
			view->mSetShadeMode(shade);
			view->mSetPolygonMode(10);
			view->mSetCullMode(cull);
			view->mEnableGlobalBlend(blend);
		}
	}
}

#include "unsorted/tObject_0040ce21.h"

int fn_00454339(short);

// FUNCTION: STARFLEETOP 0x00426886
void fn_00426141_Class::fn_00426886(unsigned int mask)
{
	int index = 0;
	tPoint3 pos = m00->m34;
	int bits = fn_00454339(mask) >> 1;
	if (bits != 0)
	{
		do
		{
			bits >>= 1;
			index++;
		}
		while (bits != 0);
	}
	static tObject_0040ce21 gotcha("Gotcha you SOB!");
	m20[index] = g_00c7c148;
	m50[index] = tPoint3(Cosine(mask) + pos.x, Sine(mask) + pos.y, pos.z) - pos;
	m98[index] = 1;
}

// The exit destructor of `gotcha`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0042694f _$E6

#include <string.h>
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tMemoryPart.h"
#include "unsorted/fn_0090bed4_Object.h"

#include "unsorted/fn_00426988_Class.h"
#include "unsorted/tObject_0042772f.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

extern tEntityMgr g_008e1060;


































































extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00426965
void fn_00426965()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f5238; its name is not known.
// FUNCTION: STARFLEETOP 0x00426976
tMatrix g_008f5238;

// FUNCTION: STARFLEETOP 0x00426988
fn_00426988_Class::fn_00426988_Class(int aID)
	: fn_00426988_Base(((char*)&aID)[3])
{
	// HYPOTHESIS: the top byte of the ID is a kind; the original reads it straight from memory.
	md8 = -1;
	md4 = aID;
	for (int i = 0; i < 20; i++)
		m10[i] = 6;
	m10[md4] = 1;
	mb0 = 0;
	mb4 = 20;
	mc4 = 0;
	mc8 = 0;
	mcc = 0;
	me0 = -2;
	me4 = 0;
	for (int j = 0; j < 3; j++)
		mb8[j] = 0;
	if (aID == gObject_0092deb4->vfunction33())
		md0 = 1;
	else
		md0 = 0;
	mdc = 0;
}

// Claimed in unsorted/fn_00522679.cpp.
char __fastcall fn_00522b29(fn_0090bed4_Object *self, int, void *pTeam);

// FUNCTION: STARFLEETOP 0x00426a4d
fn_00426988_Class::~fn_00426988_Class()
{
	if (mc4 != 0)
	{
		tMemoryPart::Search_tMemoryPart()->vfunction10((void*)mc4);
		mc4 = 0;
		mc8 = 0;
		mcc = 0;
	}
	// HYPOTHESIS: the base is the library's vector of pointers, emptied from the end.
	while (((std::vector<void*>*)this)->size() > 0)
		((std::vector<void*>*)this)->pop_back();
	// MATCH-ONLY: 0x00522b29 is claimed as a free __fastcall function with a dummy edx argument,
	// which would load edx here; the original calls it as a member with one stack argument.
	union
	{
		char (__fastcall *function)(fn_0090bed4_Object *, int, void *);
		char (fn_0090bed4_Object::*member)(void *pTeam);
	} call;
	call.function = fn_00522b29;
	(g_p0090bed4->*call.member)(this);
	if (mdc != 0)
	{
		delete mdc;
		mdc = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00426aef
void fn_00426988_Class::fn_00426aef(int aID, bool aFlag)
{
	((tObject_0042772f*)this)->fn_0042772f(aID);
	g_p0090bed4->fn_00522f7c(aID, 1, -1);
	tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(aID);
	if (ship != 0 && !ship->fn_00419ca5())
	{
		fn_00524daa_Class* obj = fn_00426bcc();
		bool skip = aFlag && !ship->field_a14;
		if (obj != 0 && !skip)
			obj->fn_00524dfa(aID);
	}
}

// FUNCTION: STARFLEETOP 0x00426b63
void fn_00426988_Class::fn_00426b63(int aID)
{
	g_p0090bed4->fn_00523027(aID, -1);
	void** p = m04;
	while (p != m08)
	{
		if (*(int*)p == aID)
		{
			fn_00603dee(p);
			break;
		}
		p++;
	}
	fn_00524daa_Class* obj = fn_00426bcc();
	if (obj != 0)
		obj->fn_00524ead(aID);
}

// FUNCTION: STARFLEETOP 0x00426bac
bool fn_00426988_Class::fn_00426bac(int aID)
{
	void** p = m04;
	while (p != m08)
	{
		if (*(int*)p == aID)
			return true;
		p++;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00426bcc
fn_00524daa_Class* fn_00426988_Class::fn_00426bcc()
{
	if (md0 != 0 && mdc == 0)
		mdc = new fn_00524daa_Class;
	return mdc;
}

// HYPOTHESIS: m60 is a ring of 20 entries walked backwards from mb4, mb0 steps.
// FUNCTION: STARFLEETOP 0x00426c23
bool fn_00426988_Class::fn_00426c23(int aValue)
{
	int idx = mb4;
	for (int i = 0; i < mb0; i++)
	{
		if (idx < 0 || idx >= 20)
			idx = 19;
		if (m60[idx] == aValue)
			return true;
		idx--;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00426c5e
void fn_00426988_Class::fn_00426c5e(int aValue)
{
	mb4++;
	if (mb4 < 0 || mb4 >= 20)
		mb4 = 0;
	m60[mb4] = aValue;
	mb0++;
	if (mb0 > 20)
		mb0 = 20;
	fn_00426d48(aValue);
}

// HYPOTHESIS: mc4 points to mc8 entries of two ints each; the entry whose first int is aValue
// is removed by shifting the later ones down. The inner loop needs an index of its own: with one
// index for both loops VC6 swaps the registers of the index and the new count.
// FUNCTION: STARFLEETOP 0x00426d48
void fn_00426988_Class::fn_00426d48(int aValue)
{
	for (int i = mc8 - 1; i >= 0; i--)
	{
		if (((int*)mc4)[i * 2] == aValue)
		{
			mc8--;
			for (int j = i; j < mc8; j++)
			{
				((int*)mc4)[j * 2] = ((int*)mc4)[j * 2 + 2];
				((int*)mc4)[j * 2 + 1] = ((int*)mc4)[j * 2 + 3];
			}
			return;
		}
	}
}

extern void *g_008e1090[0x4000];

// HYPOTHESIS: drops the entries of the table at mc4 whose first int no longer names an object
// in the table at 0x008e1090, shifting the kept ones down.
// FUNCTION: STARFLEETOP 0x00426da7
void fn_00426988_Class::fn_00426da7()
{
	int j = 0;
	int i = 0;
	int kept = 0;
	for (; i < mc8; i++)
	{
		int id = ((int*)mc4)[i * 2];
		void *p = (id < 0 || id >= 0x4000) ? NULL : g_008e1090[id];
		if (p != NULL)
		{
			kept++;
			if (j != i)
			{
				((int*)mc4)[j * 2] = id;
				((int*)mc4)[j * 2 + 1] = ((int*)mc4)[i * 2 + 1];
			}
			j++;
		}
	}
	mc8 = kept;
}

// FUNCTION: STARFLEETOP 0x00426e11
int fn_00426988_Class::fn_00426e11()
{
	return md4;
}

// FUNCTION: STARFLEETOP 0x00426e18
int fn_00426988_Class::fn_00426e18()
{
	return md8;
}

// FUNCTION: STARFLEETOP 0x00426e1f
void fn_00426988_Class::fn_00426e1f(int aValue)
{
	md8 = aValue;
}

// FUNCTION: STARFLEETOP 0x00426e2c
int fn_00426988_Class::fn_00426e2c()
{
	int value = md8;
	md8 = -1;
	return value;
}

// FUNCTION: STARFLEETOP 0x00426e40
void fn_00426988_Class::fn_00426e40(int aIndex, int aValue)
{
	m10[aIndex] = aValue;
	g_p0090bed4->fn_00523086(md4, aIndex);
}

// FUNCTION: STARFLEETOP 0x00426e61
void fn_00426988_Class::fn_00426e61(int aValue, int aIndex)
{
	if (aIndex < 3)
	{
		mb8[aIndex] += aValue;
	}
}

// FUNCTION: STARFLEETOP 0x00426e7a
int fn_00426988_Class::fn_00426e7a(int aIndex)
{
	if (aIndex < 3)
	{
		return mb8[aIndex];
	}
	return mb8[2] + mb8[1];
}

#include "unsorted/fn_00426e9b_Class.h"
// The class is in unsorted/fn_00426e9b_Class.h; empty lines keep the line numbers.














// FUNCTION: STARFLEETOP 0x00426e9b
fn_00426e9b_Class::fn_00426e9b_Class()
{
	for (int i = 0; i < 20; i++)
		m54[i] = 0;
	fn_00426ec0();
	fn_00426ed2();
	m50 = 0;
}

// FUNCTION: STARFLEETOP 0x00426ec0
void fn_00426e9b_Class::fn_00426ec0()
{
	for (int i = 0; i < 20; i++)
		m00[i] = -2;
}

// FUNCTION: STARFLEETOP 0x00426ed2
void fn_00426e9b_Class::fn_00426ed2()
{
	if (m50 == 0)
	{
		m50 = 1;
		fn_00426ef0();
	}
}

// FUNCTION: STARFLEETOP 0x00426ee2
void fn_00426e9b_Class::fn_00426ee2()
{
	fn_00426ef0();
	m50 = 0;
}

// FUNCTION: STARFLEETOP 0x00426ef0
void fn_00426e9b_Class::fn_00426ef0()
{
	for (int i = 0; i < 20; i++)
	{
		fn_00426988_Class* p = m54[i];
		if (p != 0)
		{
			delete p;
			m54[i] = 0;
		}
	}
}

// The class declares no destructor, so 0x00524daa is the compiler's own and is claimed by symbol.
// FUNCTION: STARFLEETOP 0x00524daa ??1fn_00524daa_Class@@QAE@XZ
