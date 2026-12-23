//	tETrait_DoomsdayMouth.cpp: functions of tETrait_DoomsdayMouth.
// Evidence:  class (RTTI; original file unknown)
#include "unsorted/fn_008cc620_object.h"

// HYPOTHESIS: the class derives from tETrait (unsorted/tETrait.h). It is declared on its own
// here, slot by slot as tETrait is (slot N is vfunctionN+1), because vfunction5 below keeps other
// parameter types than the base's (int, tPoint3 *, float *).
class tETrait_DoomsdayMouth
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3(void *a);
    virtual void vfunction4();
    virtual int vfunction5(int param_1, int* param_2, int param_3);
    virtual const char* vfunction6();
    virtual void vfunction7(int value);
    virtual long vfunction8();

    // HYPOTHESIS: the bytes before offset 0x18 are members of the base class.
    char unknown_4[0x14];
    // HYPOTHESIS: three dword values; their meaning and type are unknown.
    int field_18;
    int field_1c;
    int field_20;
};

// HYPOTHESIS: a pointer to the string "tETrait_DoomsdayMouth", the class's name.
extern const char* g_0085ad18;

// FUNCTION: STARFLEETOP 0x00536469
const char* tETrait_DoomsdayMouth::vfunction6()
{
    return g_0085ad18;
}

// FUNCTION: STARFLEETOP 0x005364c5
int tETrait_DoomsdayMouth::vfunction5(int param_1, int* param_2, int param_3)
{
    switch (param_1)
    {
    case 1:
        field_18 = param_2[0];
        field_1c = param_2[1];
        field_20 = param_2[2];
        break;
    }
    return 1;
}

extern char g_00c320f8;
extern long g_0085ad1c;

// FUNCTION: STARFLEETOP 0x005364e7
void fn_005364e7()
{
    if (!g_00c320f8)
    {
        g_0085ad1c = g_008cc620->vfunction2("assets/textures/pk-maw.bmp", 1, 0, 0);
    }
    g_00c320f8 = 1;
}

#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"

extern tEntityMgr g_008e1060;
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00c31fb0;
// HYPOTHESIS: 16 sets of texture coordinates, one for each frame.
extern float g_00c31ff8[16][4];
extern const float g_007b0548;	// 6.0f, half the width of the mouth's quad

// FUNCTION: STARFLEETOP 0x00536512
void tETrait_DoomsdayMouth::vfunction3(void *a)
{
    tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

    view->mSetCameraMtx(gMatrix_00c31fb0);
    view->mSetModelMtx(gMatrix_00c31fb0);
    unsigned char blend = view->mEnableGlobalBlend(1);
    unsigned int shade = view->mSetShadeMode(3);
    unsigned int cull = view->mSetCullMode(0);

    float t = g_0092f61c * 1.6f;
    t -= (int)t;
    if (t > 1.0f)
        t = 1.0f;
    view->mSetCameraMtx(gMatrix_0092f5b8);

    tPoint3 pos(0.0f, 0.0f, 0.0f);
    tPoint3 end(0.0f, 0.0f, 1.0f);
    tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24((tEntity *)vfunction8());
    if (entity)
    {
        // HYPOTHESIS: the three dwords at +0x18 are one point, relative to the entity.
        const tPoint3 &offset = *(const tPoint3 *)&field_18;
        pos = entity->vfunction29(offset, false);
        end = entity->vfunction29(offset + tPoint3(1.0f, 0.0f, 0.0f), false);
    }

    tPoint3 dir = end - pos;
    dir.mNormalize();
    tPoint3 up(0.0f, 0.0f, 1.0f);
    tPoint3 side = up % dir;
    up = side % dir;
    side.mNormalize();
    up.mNormalize();

    tMatrix rotation(
        side.x, up.x, dir.x, 0.0f,
        side.y, up.y, dir.y, 0.0f,
        side.z, up.z, dir.z, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f);
    tMatrix model = rotation;
    model.mPostTranslate(pos.x, pos.y, pos.z);
    view->mSetModelMtx(model);

    int frame = (int)(t * 16.0f);
    view->mPrimitiveTexID(g_0085ad1c);
    view->mVtxColor(1.0f, 1.0f, 1.0f);
    view->mBeginPrimitive((ePrimitiveType)7);
    view->mVtxTexCoord(g_00c31ff8[frame][0], g_00c31ff8[frame][3]);
    view->mVtxCoord(-g_007b0548, -g_007b0548, 0.0f);
    view->mVtxTexCoord(g_00c31ff8[frame][2], g_00c31ff8[frame][3]);
    view->mVtxCoord(g_007b0548, -g_007b0548, 0.0f);
    view->mVtxTexCoord(g_00c31ff8[frame][2], g_00c31ff8[frame][1]);
    view->mVtxCoord(g_007b0548, g_007b0548, 0.0f);
    view->mVtxTexCoord(g_00c31ff8[frame][0], g_00c31ff8[frame][1]);
    view->mVtxCoord(-g_007b0548, g_007b0548, 0.0f);
    view->mEndPrimitive();

    view->mEnableGlobalBlend(blend);
    view->mSetCullMode(cull);
    view->mSetShadeMode(shade);
    view->mSetCameraMtx(gMatrix_0092f5b8);
}
