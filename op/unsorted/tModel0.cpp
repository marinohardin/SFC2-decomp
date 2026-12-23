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

#include "unsorted/fn_008cc620_object.h"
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
