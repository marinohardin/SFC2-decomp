#include "unsorted/tBitmapFontEx.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is the shared empty body;
// the global and its initializer are not known.
// FUNCTION: STARFLEETOP 0x00537bb6
void fn_00537bb6() { atexit(fn_004bd431); }

// HYPOTHESIS: a constructor that zeroes six dwords; the owning class is unknown
// FUNCTION: STARFLEETOP 0x00537bc2
int* __fastcall fn_00537bc2(int* self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
    return self;
}

extern int g_00c3244c;
extern int g_00c32450;

// HYPOTHESIS: links the object at the head of a global list (head g_00c3244c, count g_00c32450)
// FUNCTION: STARFLEETOP 0x00537bd8
void __fastcall fn_00537bd8(int* self)
{
    self[6] = 0;
    self[7] = g_00c3244c;
    if (g_00c3244c != 0) {
        ((int*)g_00c3244c)[6] = (int)self;
    }
    g_00c32450++;
    g_00c3244c = (int)self;
}

// HYPOTHESIS: unlinks the object from the global list started by fn_00537bd8
// FUNCTION: STARFLEETOP 0x00537bfd
void __fastcall fn_00537bfd(int* self)
{
    if (g_00c32450 == 0) {
        g_00c32450 = 1;
    }
    if (g_00c3244c == (int)self) {
        g_00c3244c = self[7];
    }
    if (self[6] != 0) {
        ((int*)self[6])[7] = self[7];
    }
    if (self[7] != 0) {
        ((int*)self[7])[6] = self[6];
    }
    self[7] = 0;
    self[6] = 0;
    g_00c32450--;
}

extern int g_00c32454;

// FUNCTION: STARFLEETOP 0x00537c4a
tBitmapFontEx::tBitmapFontEx()
{
    g_00c32454++;
}

void __fastcall fn_004afa40(void* self);
void __stdcall fn_00736273(void* self, unsigned size, int count, void (__fastcall *dtor)(void*));

// HYPOTHESIS: vector deleting destructor of an unknown 0x18-byte class (destructor 0x004afa40);
// the class is not in a header, so it is written as a free function
// FUNCTION: STARFLEETOP 0x00537c73
void* __fastcall fn_00537c73(void* self, int, unsigned char flags)
{
    if (flags & 2) {
        int* base = (int*)self - 1;
        fn_00736273(self, 0x18, *base, fn_004afa40);
        if (flags & 1) {
            operator delete(base);
        }
        return base;
    }
    fn_004afa40(self);
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}

// HYPOTHESIS: the glyph record. Its constructor is 0x00537bc2, its destructor shares the body at
// 0x004afa40, and 0x00537c73 is its vector deleting destructor.
class fn_00537bc2_Object
{
public:
    fn_00537bc2_Object() { fn_00537bc2((int *)this); }
    ~fn_00537bc2_Object() { fn_004afa40(this); }

    unsigned char *m00;     // the pixels, m08 * m0c bytes
    int m04;
    int m08;
    int m0c;
    int m10;
    int m14;
};

// FUNCTION: STARFLEETOP 0x00537cbe
tBitmapFontEx::~tBitmapFontEx()
{
    delete[] field_08;
    if (field_04 != 0) {
        operator delete(field_04);
    }
    g_00c32454--;
    if (field_20 != 0) {
        field_20 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00537cf5
void *tBitmapFontEx::vfunction1(unsigned short index)
{
    if (index < field_0C) {
        return (char *)field_08 + index * 0x18;
    }
    return 0;
}

long __fastcall fn_005e8efa( void* self );

// FUNCTION: STARFLEETOP 0x00537d0f
int tBitmapFontEx::vfunction3( unsigned short *text, int length )
{
    int width = 0;
    if (text == 0) {
        return 0;
    }
    if (length < 0) {
        while (text[length] != 0) {
            length++;
        }
    }

    // The width is cleared a second time here: with one clear only, VC6 keeps `this` in ebx and the
    // width on the stack, the reverse of the original.
    width = 0;
    for (int i = 0; i < length; i++) {
        // HYPOTHESIS: the glyph record shares the width getter 0x005e8efa with other classes
        void *glyph = vfunction1(text[i]);
        if (glyph != 0) {
            width += fn_005e8efa(glyph);
        }
    }
    return width;
}

#include <string.h>

// FUNCTION: STARFLEETOP 0x00537d66
void tBitmapFontEx::vfunction4( void *buffer, int size )
{
    if (field_04 != 0 && size != 0) {
        strncpy((char *)buffer, (char *)field_04, size);
    }
}

#include <stdio.h>

// HYPOTHESIS: the C library's _splitpath, from its arguments; the symbol table has no name for it.
extern "C" void fn_00738a6f( const char *path, char *drive, char *dir, char *name, char *extension );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x00537d88
bool tBitmapFontEx::vfunction7( const char *name )
{
    FILE *fp = fopen(name, "rb");
    if (fp == 0) {
        return false;
    }
    if (field_04 != 0) {
        operator delete(field_04);
    }
    char base[0x100];
    fn_00738a6f(name, 0, 0, base, 0);
    field_04 = new char[strlen(base) + 1];
    strcpy((char *)field_04, base);
    if (field_08 != 0) {
        delete[] field_08;
        field_08 = 0;
    }
    fread(&field_10, 4, 1, fp);
    fread(&field_14, 4, 1, fp);
    fread(&field_0C, 4, 1, fp);
    field_08 = new fn_00537bc2_Object[field_0C];
    for (int i = 0; i < field_0C; i++) {
        fread(&field_08[i].m10, 4, 1, fp);
        fread(&field_08[i].m14, 4, 1, fp);
        fread(&field_08[i].m04, 4, 1, fp);
        fread(&field_08[i].m08, 4, 1, fp);
        fread(&field_08[i].m0c, 4, 1, fp);
        if (field_08[i].m0c * field_08[i].m08 != 0) {
            field_08[i].m00 = new unsigned char[field_08[i].m0c * field_08[i].m08];
            fread(field_08[i].m00, 1, field_08[i].m0c * field_08[i].m08, fp);
        }
    }
    fclose(fp);
    return true;
}

// FUNCTION: STARFLEETOP 0x00537f66
void tBitmapFontEx::vfunction8( int name )
{
    // HYPOTHESIS: the parameter is a name pointer held as an int; the original reuses its slot as the loop counter
    FILE *fp = fopen((const char *)name, "wb");
    fwrite(&field_10, 4, 1, fp);
    fwrite(&field_14, 4, 1, fp);
    fwrite(&field_0C, 4, 1, fp);
    for (int i = 0; i < field_0C; i++) {
        fwrite(&field_08[i].m10, 4, 1, fp);
        fwrite(&field_08[i].m14, 4, 1, fp);
        fwrite(&field_08[i].m04, 4, 1, fp);
        fwrite(&field_08[i].m08, 4, 1, fp);
        fwrite(&field_08[i].m0c, 4, 1, fp);
        if (field_08[i].m0c * field_08[i].m08 != 0) {
            fwrite(field_08[i].m00, 1, field_08[i].m0c * field_08[i].m08, fp);
        }
    }
    fflush(fp);
    fclose(fp);
}
