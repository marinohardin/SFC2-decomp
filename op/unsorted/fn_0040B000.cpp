// Unit:      unsorted/fn_0040B000.cpp
// Functions: 0x0040b633 to 0x0040b6bc, 4 in op/UNITS.tsv
// Original source file unknown (marker unit).

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040b627
void fn_0040b627()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: an object owning three heap blocks at +0x10, +0x18 and +0x1c; the class
// name is unknown.
class fn_0040b659_Object {
public:
    fn_0040b659_Object();
    void fn_0040b659();
    long m_0;   // +0x00 HYPOTHESIS: the link of the cursor's image list
    short m_4;  // +0x04
    short m_6;  // +0x06
    short m_8;  // +0x08
    short m_a;  // +0x0a
    long m_c;   // +0x0c
    char *m_10; // +0x10
    long m_14;  // +0x14
    char *m_18; // +0x18
    char *m_1c; // +0x1c
};

// FUNCTION: STARFLEETOP 0x0040b633
fn_0040b659_Object::fn_0040b659_Object()
{
    m_0 = 0;
    m_4 = 0;
    m_6 = 0;
    m_8 = 0;
    m_a = 0;
    m_c = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_1c = 0;
}

// FUNCTION: STARFLEETOP 0x0040b659
void fn_0040b659_Object::fn_0040b659()
{
    if (m_10)
        delete m_10;
    if (m_18)
        delete m_18;
    if (m_1c)
        delete m_1c;
}

#include "unsorted/fn_0040b688_cursor.h"

#include <string.h>

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x0040b688
fn_0040b688_cursor::fn_0040b688_cursor(char *name)
{
    m_next = 0;
    m_4 = new char[strlen(name) + 1];
    strcpy(m_4, name);
    m_8 = 0;
    m_c = 0;
}

// The image list at +0xc links through each image's first dword; an image's blocks are
// those fn_0040b659 frees.
// FUNCTION: STARFLEETOP 0x0040b6bc
fn_0040b688_cursor::~fn_0040b688_cursor()
{
    if (m_4)
        delete m_4;
    while (m_c) {
        fn_0040b659_Object *image = (fn_0040b659_Object *)m_c;
        m_c = *(struct fn_0040c183_image **)image;
        image->fn_0040b659();
        delete image;
    }
}
