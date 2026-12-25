#include "Tiger/tbasicfile.h"
#include "unsorted/tObject_0092deb4.h"

void __cdecl fn_007364c0(char* aDest, const char* aSource);

extern char g_00917e74;
extern long g_00842c20;

// HYPOTHESIS: the 0x7c-byte header fn_004584d9 writes to the file it opens; names unknown.
struct fn_004584d9_Header
{
    long m00;
    char m04[0x50];
    char m54[0x20];
    long m74;
    long m78;
};

// HYPOTHESIS: slot 38 of the object at 0x0092deb4 takes one argument here; tObject_0092deb4.h
// declares it with none. The cast calls through a vcall thunk, so fn_0045860b stays partial until
// the header declares the argument and the call is written directly.
typedef void (tObject_0092deb4::*tSlot38)(long a);

#include "unsorted/fn_0045849e_Object.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/fn_0052b31f_owner.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tObject_0096ed60.h"











// FUNCTION: STARFLEETOP 0x0045849e
fn_0045849e_Object::fn_0045849e_Object()
{
    m00 = 0;
    m08 = 0;
}

// FUNCTION: STARFLEETOP 0x004584ad
void fn_0045849e_Object::fn_004584ad()
{
    if (m08) {
        m08->mClose();
        m08->mDispose();
        m08 = 0;
    }
    if (m00 == 2)
        fn_0045860b();
    m00 = 0;
}

// FUNCTION: STARFLEETOP 0x004584d9
int fn_0045849e_Object::fn_004584d9(const char* a1, const char* a2, const char* a3, long a4)
{
    g_00917e74 = 0;
    if (m00 == 0) {
        m08 = tBasicFile::mNewBasicFile();
        if (m08 && m08->mOpenForWrite(a1)) {
            fn_004584d9_Header header;
            header.m04[0] = 0;
            header.m00 = g_00842c20;
            fn_007364c0(header.m04, a2);
            fn_007364c0(header.m54, a3);
            header.m74 = a4;
            header.m78 = gObject_0092deb4->vfunction39();
            m08->mWrite(&header, sizeof(header));
            m00 = 1;
            return 1;
        }
    }
    return 0;
}

// HYPOTHESIS: the original returns an int (exact when declared so); it is bool here because
// fn_00434439 keeps the result in a bool without a test and is exact only with this declaration.
// FUNCTION: STARFLEETOP 0x00458562
bool fn_0045849e_Object::fn_00458562(const char* aName)
{
    g_00917e74 = 1;
    ((fn_0045d3ad_Object*)&g_0090bed8)->fn_0045d3fd(1.0f);
    ((fn_0052b31f_owner*)&gObject_0096ed60)->fn_0052b31f();
    if (m00 == 0) {
        // The original reads m78 unset when a file is already open.
        fn_004584d9_Header header;
        if (m08 == 0) {
            m08 = tBasicFile::mNewBasicFile();
            if (m08) {
                if (m08->mOpenForRead(aName)) {
                    m04 = gObject_0092deb4->vfunction39();
                    m08->mRead(&header, sizeof(header));
                    if (header.m00 != g_00842c20)
                        fn_004584ad();
                } else
                    fn_004584ad();
            }
        }
        if (m08) {
            reinterpret_cast<fn_0047da06_slots*>(gObject_0092deb4)->vfunction38(header.m78);
            m00 = 2;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x0045860b
int fn_0045849e_Object::fn_0045860b()
{
    if (m00 == 2) {
        (gObject_0092deb4->*(tSlot38)&tObject_0092deb4::vfunction38)(m04);
        if (m08) {
            m08->mClose();
            m08->mDispose();
            m08 = 0;
        }
        m00 = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00458648
void fn_0045849e_Object::fn_00458648(unsigned long* size, char* buffer)
{
    if (m08 && m00 == 2) {
        m08->mRead(size, 4);
        m08->mRead(buffer, *size);
    } else {
        *buffer = 0;
        *size = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00458687
void fn_0045849e_Object::fn_00458687(unsigned long* size, char* buffer)
{
    if (m08 && m00 == 1) {
        m08->mWrite(size, 4);
        m08->mWrite(buffer, *size);
    }
}

// FUNCTION: STARFLEETOP 0x004586b6
int fn_0045849e_Object::fn_004586b6()
{
    if (m08)
        return m08->mEOF();
    return 1;
}
// FUNCTION: STARFLEETOP 0x004586de
// FUNCTION: STARFLEETOP 0x004586d4
fn_0045849e_Object g_0090b670;
