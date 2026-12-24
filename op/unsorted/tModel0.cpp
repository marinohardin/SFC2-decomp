// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// The classes are in unsorted/tModel0.h and unsorted/t3DModel.h; empty lines keep the line numbers.
#include "unsorted/tModel0.h"
#include "dmp3d/common/stream_basicfile.h"
extern float g_f0083e7ac;	// "ambientlighting", clamped to 0..0.5
// HYPOTHESIS: a chunk header of two 4-byte values, the tag and the data size, as in
// unsorted/fn_0042DD9B.cpp.
struct tChunk_0042dd9b;
tStream_BasicFile *fn_0042dd9b(tStream_BasicFile *stream, tChunk_0042dd9b *chunk);
tStream_BasicFile &operator>>(tStream_BasicFile &stream, tPoint3 &point);

#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"
#include <math.h>
// HYPOTHESIS: three sets (ship, starbase, organic) of light, medium and heavy damage; the first
// table has the "SI" textures. The 0x24 bytes between the two addresses fit nine handles.
extern long g_008f57f8[3][3];
extern long g_008f581c[3][3];
extern bool g_008f5884;	// the damage textures are loaded
// FUNCTION: STARFLEETOP 0x0042def5
tModel0::tModel0()
{
	if( !g_008f5884 )
	{
		g_008f581c[0][0] = g_008cc620->vfunction2( "assets/textures/light damage.bmp", 1, 1, 0 );
		g_008f581c[0][1] = g_008cc620->vfunction2( "assets/textures/medium damage.bmp", 1, 1, 0 );
		g_008f581c[0][2] = g_008cc620->vfunction2( "assets/textures/heavy damage.bmp", 1, 1, 0 );
		g_008f57f8[0][0] = g_008cc620->vfunction2( "assets/textures/light damage si.bmp", 1, 1, 0 );
		g_008f57f8[0][1] = g_008cc620->vfunction2( "assets/textures/medium damage si.bmp", 1, 1, 0 );
		g_008f57f8[0][2] = g_008cc620->vfunction2( "assets/textures/heavy damage si.bmp", 1, 1, 0 );
		g_008f581c[1][0] = g_008cc620->vfunction2( "assets/textures/starbase damage light.bmp", 1, 1, 0 );
		g_008f581c[1][1] = g_008cc620->vfunction2( "assets/textures/starbase damage medium.bmp", 1, 1, 0 );
		g_008f581c[1][2] = g_008cc620->vfunction2( "assets/textures/starbase damage heavy.bmp", 1, 1, 0 );
		g_008f57f8[1][0] = g_008cc620->vfunction2( "assets/textures/starbase damage lightSI.bmp", 1, 1, 0 );
		g_008f57f8[1][1] = g_008cc620->vfunction2( "assets/textures/starbase damage mediumSI.bmp", 1, 1, 0 );
		g_008f57f8[1][2] = g_008cc620->vfunction2( "assets/textures/starbase damage heavySI.bmp", 1, 1, 0 );
		g_008f581c[2][0] = g_008cc620->vfunction2( "assets/textures/organic damage light.bmp", 1, 1, 0 );
		g_008f581c[2][1] = g_008cc620->vfunction2( "assets/textures/organic damage medium.bmp", 1, 1, 0 );
		g_008f581c[2][2] = g_008cc620->vfunction2( "assets/textures/organic damage heavy.bmp", 1, 1, 0 );
		g_008f57f8[2][0] = g_008cc620->vfunction2( "assets/textures/organic damage lightSI.bmp", 1, 1, 0 );
		g_008f57f8[2][1] = g_008cc620->vfunction2( "assets/textures/organic damage mediumSI.bmp", 1, 1, 0 );
		g_008f57f8[2][2] = g_008cc620->vfunction2( "assets/textures/organic damage heavySI.bmp", 1, 1, 0 );
		g_008f5884 = true;
	}
	field_08 = 0;
	field_0c = 0;
	field_10 = 0;
	field_14 = 0;
	field_18 = 0;
	field_1c = 0;
	field_20 = 0;
	field_24 = 0.0f;
	field_28 = 0.0f;
	field_04 = 0;
}
// FUNCTION: STARFLEETOP 0x0042e141
void tModel0::fn_0042e141(unsigned int param_1)
{
    field_1c = param_1 | 0x80000000;
}

// FUNCTION: STARFLEETOP 0x0042e150
void tModel0::fn_0042e150()
{
    field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x0042e155
bool tModel0::fn_0042e155(unsigned int param_1)
{
    field_04 = param_1;
    return true;
}

// FUNCTION: STARFLEETOP 0x0042e161
float tModel0::fn_0042e161()
{
    return field_24;
}

// FUNCTION: STARFLEETOP 0x0042e165
float tModel0::fn_0042e165()
{
    return field_28;
}

// FUNCTION: STARFLEETOP 0x0042e169
// FUNCTION: STARFLEETOP 0x0042e185
tModel0::~tModel0()
{
    fn_0042e1c7();
}

// FUNCTION: STARFLEETOP 0x0042e1c7
void tModel0::fn_0042e1c7()
{
    if (field_20)
    {
        delete field_20;
        field_20 = 0;
    }
    if (field_0c)
    {
        delete field_0c;
        field_0c = 0;
    }
    if (field_14)
    {
        for (unsigned int i = 0; i < field_10; i++)
        {
            if (field_14[i])
                delete field_14[i];
        }
        delete field_14;
        field_14 = 0;
    }
    if (field_18)
    {
        for (unsigned int i = 0; i < field_10; i++)
        {
            if (field_18[i])
            {
                // the polygon's corners, at +0x18
                void* corners = *(void**)((char*)field_18[i] + 0x18);
                if (corners)
                    delete corners;
                delete field_18[i];
            }
        }
        delete field_18;
        field_18 = 0;
    }
    field_08 = 0;
    field_10 = 0;
}

// Reads the model's chunks from the stream up to the position end.
// HYPOTHESIS: the parameters are those 0x0042f121 is given; the last is not used here. The success
// path is written inside the loop because the original keeps it before the shared failure path.
// FUNCTION: STARFLEETOP 0x0042e26b
bool tModel0::vfunction2(unsigned long end, tStream_BasicFile* stream, tEntry_0042f918* entries, char* strings)
{
    stream->mByteInput(&field_08, 4);
    stream->mByteInput(&field_10, 4);
    field_0c = new tPoint3[field_08];
    if (!field_0c)
        goto failed;
    field_14 = new void*[field_10];
    if (!field_14)
        goto failed;
    unsigned int i;
    for (i = 0; i < field_10; i++)
        field_14[i] = 0;

    unsigned int polygon;
    polygon = 0;
    for (;;)
    {
        if (stream->mGetPos() >= end)
        {
            // HYPOTHESIS: an entry is 0x24 bytes and has a float at +0x08; the polygon's second
            // value is the entry's index.
            for (i = 0; i < field_10; i++)
                *(float*)((char*)entries + ((int*)field_14[i])[1] * 0x24 + 8) = g_f0083e7ac;

            if (field_08)
            {
                field_24 = field_28 = field_0c[0].y;
                for (i = 1; i < field_08; i++)
                {
                    if (field_0c[i].y > field_24)
                        field_24 = field_0c[i].y;
                    else if (field_0c[i].y < field_28)
                        field_28 = field_0c[i].y;
                }
            }
            return true;
        }

        unsigned long chunk[2];
        fn_0042dd9b(stream, (tChunk_0042dd9b*)chunk);
        unsigned long start = stream->mGetPos();
        switch (chunk[0])
        {
        case 0x594c4f50:	// "POLY"
            if (polygon < field_10)
            {
                int count;
                stream->mByteInput(&count, 4);
                // HYPOTHESIS: the polygon (see field_14) and its corners are one allocation.
                int* data = (int*)new char[(count + 1) * 0x1c];
                if (!data)
                    goto failed;
                field_14[polygon++] = data;
                fn_0042ee2c_Object* corners = (fn_0042ee2c_Object*)(data + 7);
                data[0] = count;
                *(fn_0042ee2c_Object**)&data[6] = corners;
                stream->mByteInput(&data[1], 4);
                *stream >> *(tPoint3*)&data[2];
                for (int j = 0; j < count; j++)
                {
                    stream->mByteInput(&corners[j].field_00, 2);
                    stream->mByteInput(&corners[j].field_02, 2);
                    *stream >> *(tPoint3*)&corners[j].field_04;
                    stream->mByteInput(&corners[j].field_10, 4);
                    stream->mByteInput(&corners[j].field_14, 4);
                    stream->mByteInput(&corners[j].field_18, 4);
                }
            }
            break;
        case 0x53585456:	// "VTXS"
            for (i = 0; i < field_08; i++)
                *stream >> field_0c[i];
            break;
        }
        stream->mSetPos((chunk[1] + start + 3) & ~3);
    }

failed:
    fn_0042e1c7();
    return false;
}

// HYPOTHESIS: a texture's handle and a word that is 0 here. An entry ends with two of them, which
// the original copies as structures; the exe gives no name for the type.
struct fn_0042e4b2_Layer
{
    long field_00;
    long field_04;
};

// Draws the model with the entries' textures, then again with a damage texture over it.
// HYPOTHESIS: param_3 is the damage, from 0 to 1, and param_4 the texture set (ship, starbase,
// organic), as the tables' use shows.
// FUNCTION: STARFLEETOP 0x0042e4b2
void tModel0::vfunction3(tView3D* param_1, tEntry_0042f918* param_2, float param_3, int param_4)
{
    if (field_1c & 0x80000000)
        param_1->mSetShadeMode(field_1c & 0x7fffffff);
    else
        param_1->mSetShadeMode(5);
    if (field_04 & 1)
        param_1->mSetCullMode(0);
    else
        param_1->mSetCullMode(1);
    unsigned int winding = param_1->mSetWinding(6);
    if (field_04 & 2)
        param_1->mEnableGlobalBlend(true);
    else
        param_1->mEnableGlobalBlend(false);
    param_1->mSubmitVertices(field_08, field_0c);
    param_1->vfunction80(param_2);
    if (field_04 & 4)
        param_1->mEnableZWrite(false);
    if (field_10)
        param_1->vfunction81(field_10, field_14, true);

    int level = (int)(param_3 * 4.0f + 0.5f) - 1;
    if (level >= 3)
        level = 2;
    if (level >= 0)
    {
        vfunction16();
        unsigned char alphaTest = param_1->mAlphaTestEnable(true);
        if (field_10 && field_18)
        {
            tGLRgbQuad white;
            white.field_0x00 = 255;
            white.field_0x01 = 255;
            white.field_0x02 = 255;
            white.field_0x03 = 255;
            fn_0042e4b2_Layer layers[2];
            layers[0].field_00 = g_008f581c[param_4][level];
            layers[0].field_04 = 0;
            layers[1].field_00 = g_008f57f8[param_4][level];
            layers[1].field_04 = 0;
            // MATCH-ONLY: a tEntry_0042f918, written by offset because only
            // unsorted/t3DVisual_Model.cpp declares its members. The test of a local array's address
            // suggests an inlined constructor with an optional pointer to the textures.
            long entry[9];
            const fn_0042e4b2_Layer* source = layers;
            float ambient = g_f0083e7ac;
            entry[0] = 0x23;
            *(tGLRgbQuad*)&entry[1] = white;
            *(float*)&entry[2] = ambient;
            *(float*)&entry[3] = 1.0f;
            *(float*)&entry[4] = 0.0f;
            if (source)
            {
                *(fn_0042e4b2_Layer*)&entry[5] = source[0];
                *(fn_0042e4b2_Layer*)&entry[7] = source[1];
            }
            param_1->vfunction80(entry);
            param_1->vfunction81(field_10, field_18, true);
        }
        param_1->mAlphaTestEnable(alphaTest);
    }
    param_1->mSetWinding(winding);
    param_1->mEnableZWrite(true);
}

// FUNCTION: STARFLEETOP 0x0042e650
void tModel0::vfunction6(float param_1)
{
    if (field_08)
    {
        if (!field_20)
        {
            tPoint3* points = new tPoint3[field_08];
            if (!points)
                return;
            field_20 = field_0c;
            field_0c = points;
        }
        for (unsigned int i = 0; i < field_08; i++)
            field_0c[i] = field_20[i] * param_1;
    }
}

// Draws the model corner by corner with the global blend on, then again with a damage texture.
// HYPOTHESIS: param_3 is the grey level of the vertex colour, param_4 the damage from 0 to 1, and
// param_5 the texture set, as in vfunction3.
// FUNCTION: STARFLEETOP 0x0042e6d0
void tModel0::vfunction4(tView3D* param_1, tEntry_0042f918* param_2, float param_3, float param_4, int param_5)
{
    if (field_1c & 0x80000000)
        param_1->mSetShadeMode(field_1c & 0x7fffffff);
    else
        param_1->mSetShadeMode(5);
    param_1->mSetCullMode(1);
    unsigned int winding = param_1->mSetWinding(7);
    if (field_10)
    {
        unsigned char blend = param_1->mEnableGlobalBlend(true);
        param_1->mVtxColor(param_3, param_3, param_3);
        param_1->mSetPolygonMode(10);
        int texture = 0;
        param_1->mPrimitiveTexID(0);
        for (unsigned int i = 0; i < field_10; i++)
        {
            // the texture's handle, at +0x14 of the 0x24-byte entry (see vfunction2)
            int handle = *(int*)((char*)param_2 + ((int*)field_14[i])[1] * 0x24 + 0x14);
            if (texture != handle)
            {
                texture = handle;
                param_1->mPrimitiveTexID(handle);
            }
            param_1->mBeginPrimitive((ePrimitiveType)9);
            for (int j = 0; j < *(int*)field_14[i]; j++)
            {
                param_1->mVtxNormal(*(tPoint3*)&(*(fn_0042ee2c_Object**)((char*)field_14[i] + 0x18))[j].field_04);
                param_1->mVtxTexCoord(*(tPoint2*)&(*(fn_0042ee2c_Object**)((char*)field_14[i] + 0x18))[j].field_10);
                param_1->mVtxCoord(field_0c[(*(fn_0042ee2c_Object**)((char*)field_14[i] + 0x18))[j].field_00]);
            }
            param_1->mEndPrimitive();
        }
        param_1->mEnableGlobalBlend(blend);
    }

    int level = (int)(param_4 * 4.0f + 0.5f) - 1;
    if (level >= 3)
        level = 2;
    if (level >= 0 && field_18)
    {
        unsigned char blend = param_1->mEnableGlobalBlend(true);
        param_1->mVtxColor(param_3, param_3, param_3);
        param_1->mSetPolygonMode(10);
        param_1->mPrimitiveTexID(g_008f581c[param_5][level]);
        vfunction16();
        unsigned char alphaTest = param_1->mAlphaTestEnable(true);
        for (unsigned int i = 0; i < field_10; i++)
        {
            param_1->mBeginPrimitive((ePrimitiveType)9);
            for (int j = 0; j < *(int*)field_14[i]; j++)
            {
                param_1->mVtxNormal(*(tPoint3*)&(*(fn_0042ee2c_Object**)((char*)field_18[i] + 0x18))[j].field_04);
                param_1->mVtxTexCoord(*(tPoint2*)&(*(fn_0042ee2c_Object**)((char*)field_18[i] + 0x18))[j].field_10);
                param_1->mVtxCoord(field_0c[(*(fn_0042ee2c_Object**)((char*)field_18[i] + 0x18))[j].field_00]);
            }
            param_1->mEndPrimitive();
        }
        param_1->mAlphaTestEnable(alphaTest);
        param_1->mEnableGlobalBlend(blend);
    }
    param_1->mSetWinding(winding);
}

// Draws one run of polygons (see field_2c), then again with the heavy damage texture over it.
// HYPOTHESIS: param_3 is the run's index and param_4 the texture set, as in vfunction3.
// FUNCTION: STARFLEETOP 0x0042e9d6
void tModel0::vfunction5(tView3D* param_1, tEntry_0042f918* param_2, unsigned int param_3, int param_4)
{
    if (field_10)
    {
        if (!field_2c.field_00)
            fn_0042ef28();
        if (param_3 < field_2c.field_08)
        {
            if (field_1c & 0x80000000)
                param_1->mSetShadeMode(field_1c & 0x7fffffff);
            else
                param_1->mSetShadeMode(5);
            param_1->mSetCullMode(1);
            unsigned int winding = param_1->mSetWinding(6);
            unsigned int first = param_3 ? field_2c.field_04[param_3 - 1] : 0;
            unsigned int count = field_2c.field_04[param_3] - first;
            param_1->vfunction80(param_2);
            param_1->mSubmitVertices(field_08, field_0c);
            param_1->vfunction81(count, field_14 + first, true);
            vfunction16();
            unsigned char alphaTest = param_1->mAlphaTestEnable(true);
            if (count && field_18)
            {
                tGLRgbQuad white;
                white.field_0x00 = 255;
                white.field_0x01 = 255;
                white.field_0x02 = 255;
                white.field_0x03 = 255;
                fn_0042e4b2_Layer layers[2];
                layers[0].field_00 = g_008f581c[param_4][2];
                layers[0].field_04 = 0;
                layers[1].field_00 = g_008f57f8[param_4][2];
                layers[1].field_04 = 0;
                // MATCH-ONLY: a tEntry_0042f918 written by offset, as in vfunction3.
                long entry[9];
                const fn_0042e4b2_Layer* source = layers;
                float ambient = g_f0083e7ac;
                entry[0] = 0x23;
                *(tGLRgbQuad*)&entry[1] = white;
                *(float*)&entry[2] = ambient;
                *(float*)&entry[3] = 1.0f;
                *(float*)&entry[4] = 0.0f;
                if (source)
                {
                    *(fn_0042e4b2_Layer*)&entry[5] = source[0];
                    *(fn_0042e4b2_Layer*)&entry[7] = source[1];
                }
                param_1->vfunction80(entry);
                param_1->vfunction81(count, field_18 + first, true);
            }
            param_1->mAlphaTestEnable(alphaTest);
            param_1->mSetWinding(winding);
        }
    }
}












// Makes the damage overlay's polygons:copies of the model's, with texture coordinates projected
// along the largest component of the polygon's normal.
// HYPOTHESIS: height is the model's extent in y, from slots 13 and 14; a tall model gets a larger
// pattern.
// FUNCTION: STARFLEETOP 0x0042eb52
void tModel0::vfunction16()
{
    float height = fn_0042e161() - fn_0042e165();
    if (field_10 && !field_18)
    {
        field_18 = new void*[field_10];
        for (unsigned int i = 0; i < field_10; i++)
        {
            field_18[i] = new fn_0042eb52_Polygon;
            ((fn_0042eb52_Polygon*)field_18[i])->field_00 = ((fn_0042eb52_Polygon*)field_14[i])->field_00;
            ((fn_0042eb52_Polygon*)field_18[i])->field_04 = 0;
            ((fn_0042eb52_Polygon*)field_18[i])->field_08 = ((fn_0042eb52_Polygon*)field_14[i])->field_08;
            ((fn_0042eb52_Polygon*)field_18[i])->field_14 = ((fn_0042eb52_Polygon*)field_14[i])->field_14;
            if (((fn_0042eb52_Polygon*)field_14[i])->field_00)
            {
                ((fn_0042eb52_Polygon*)field_18[i])->field_18 = new fn_0042ee2c_Object[((fn_0042eb52_Polygon*)field_14[i])->field_00];
                for (int j = 0; j < ((fn_0042eb52_Polygon*)field_14[i])->field_00; j++)
                {
                    ((fn_0042eb52_Polygon*)field_18[i])->field_18[j] = ((fn_0042eb52_Polygon*)field_14[i])->field_18[j];
                    float scale = (height > 7.5f ? 0.15 : 1.0) * 0.1875;
                    if (fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.x) > fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.y)
                        && fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.x) > fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.z))
                    {
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_10 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].y + 0.5f;
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_14 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].z + 0.5f;
                    }
                    else if (fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.y) > fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.x)
                        && fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.y) > fabs((double)((fn_0042eb52_Polygon*)field_18[i])->field_08.z))
                    {
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_10 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].x + 0.5f;
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_14 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].z + 0.5f;
                    }
                    else
                    {
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_10 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].x + 0.5f;
                        ((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_14 = scale * field_0c[((fn_0042eb52_Polygon*)field_18[i])->field_18[j].field_00].y + 0.5f;
                    }
                }
            }
            else
                ((fn_0042eb52_Polygon*)field_18[i])->field_18 = 0;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0042ee2c
fn_0042ee2c_Object& fn_0042ee2c_Object::operator=(const fn_0042ee2c_Object& other)
{
    field_00 = other.field_00;
    field_02 = other.field_02;
    field_04 = other.field_04;
    field_08 = other.field_08;
    field_0c = other.field_0c;
    field_10 = other.field_10;
    field_14 = other.field_14;
    field_18 = other.field_18;
    return *this;
}

// FUNCTION: STARFLEETOP 0x0042ee67
unsigned int tModel0::fn_0042ee67()
{
    if (!field_2c.field_00)
        fn_0042ef28();
    return field_2c.field_08;
}

// FUNCTION: STARFLEETOP 0x0042ee7a
bool tModel0::vfunction8(tPoint3* param_1, unsigned int param_2)
{
    if (!field_2c.field_00)
        fn_0042ef28();
    if (!param_1)
        return false;
    param_1->mSet(0.0f, 0.0f, 0.0f);
    if (param_2 >= field_2c.field_08)
        return false;
    if (!field_2c.field_0c)
        return false;
    *param_1 = field_2c.field_0c[param_2];
    return true;
}

// FUNCTION: STARFLEETOP 0x0042eecf
bool tModel0::vfunction11(unsigned int param_1, void** param_2, int* param_3, tPoint3** param_4)
{
    if (!field_10)
        return false;
    if (!field_2c.field_00)
        fn_0042ef28();
    if (param_1 >= field_2c.field_08)
        return false;
    unsigned int first = param_1 ? field_2c.field_04[param_1 - 1] : 0;
    unsigned int count = field_2c.field_04[param_1] - first;
    *param_2 = field_14 + first;
    *param_3 = count;
    *param_4 = field_0c;
    return true;
}
