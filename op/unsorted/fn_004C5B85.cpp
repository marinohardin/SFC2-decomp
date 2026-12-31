// The classes are in unsorted/Object_004c5b85.h; empty lines keep the line numbers.
#include "unsorted/Object_004c5b85.h"































#include "unsorted/tState_Tactical.h"
#include <string.h>
#include "unsorted/c_0046aa10_msg.h"
// HYPOTHESIS: the types of these three, as the unit that defines them gives them.
char fn_0046a75b(unsigned int);
bool fn_0046a9e2();
char fn_0046a9f3();
extern char g_00c38458;    // "ASCIICharacterSet"
// HYPOTHESIS: the return and parameter types of these two.
int fn_004c5f98(int);
int fn_004c6021(int);

extern "C" int atexit( void ( *func )( void ) );
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global with an empty destructor (the lone
// `ret` at 0x004bd431); the object is not known, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004c5b79
void fn_004c5b79()
{
    atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004c5b85
Object_004c5b85::Object_004c5b85()
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0c = false;
}

// FUNCTION: STARFLEETOP 0x004c5b95
void __fastcall fn_004c5b95(void *self)
{
    Record_004c5b85 *node = ((Object_004c5b85 *)self)->field_00;
    while (node) { Record_004c5b85 *next = node->next; delete node; node = next; }
    node = ((Object_004c5b85 *)self)->field_04;
    while (node) { Record_004c5b85 *next = node->next; delete node; node = next; }
    node = ((Object_004c5b85 *)self)->field_08;
    while (node) { Record_004c5b85 *next = node->next; delete node; node = next; }
}

// FUNCTION: STARFLEETOP 0x004c5bdd
void Object_004c5b85::fn_004c5bdd()
{
    field_0c = !field_0c;
}

// FUNCTION: STARFLEETOP 0x004c5be8
bool Object_004c5b85::fn_004c5be8(int field_04, int field_10, int field_0c, int field_08, int field_14)
{
    Record_004c5b85 *node = new Record_004c5b85(field_04, field_10, field_0c, field_08, field_14);
    if (!node) return false;
    node->next = this->field_04;
    this->field_04 = node;
    return true;
}

// FUNCTION: STARFLEETOP 0x004c5c33
bool Object_004c5b85::fn_004c5c33(int field_04, int field_10, int field_0c, int field_08, int field_14)
{
    if (field_10)
        fn_004c5d08(field_10, field_14);
    fn_004c5cdf(field_04, field_0c, field_08);
    Record_004c5b85 *node = new Record_004c5b85(field_04, field_10, field_0c, field_08, field_14);
    if (!node) return false;
    node->next = this->field_00;
    this->field_00 = node;
    return true;
}

// FUNCTION: STARFLEETOP 0x004c5ca1
void Object_004c5b85::fn_004c5ca1(int a)
{
    if (!field_0c) {
        for (Record_004c5b85 *node = field_00; node; node = node->next)
            if (node->fn_004c5df6(a))
                return;
    } else {
        for (Record_004c5b85 *node = field_04; node; node = node->next)
            if (node->fn_004c5df6(a))
                return;
    }
}

// FUNCTION: STARFLEETOP 0x004c5cdf
void Object_004c5b85::fn_004c5cdf(int field_04, int field_0c, int field_08)
{
    Record_004c5b85 *node;
    while ((node = fn_004c5d80(field_04, field_0c, field_08)) != 0)
        fn_004c5dbf(node);
}

// FUNCTION: STARFLEETOP 0x004c5d08
void Object_004c5b85::fn_004c5d08(int field_10, int field_14)
{
    Record_004c5b85 *node;
    while ((node = fn_004c5d5f(field_10, field_14)) != 0) {
        fn_004c5dbf(node);
        field_14 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x004c5d2e
int Object_004c5b85::fn_004c5d2e(int field_10, int field_14)
{
    Record_004c5b85 *node = fn_004c5d5f(field_10, field_14);
    if (node)
        return !g_00c38458 ? fn_004c5f98(node->field_04) : fn_004c6021(node->field_04);
    return 0;
}

// FUNCTION: STARFLEETOP 0x004c5d5f
Record_004c5b85 *Object_004c5b85::fn_004c5d5f(int field_10, int field_14)
{
    Record_004c5b85 *node = field_00;
    while (node) {
        if (node->field_10 == field_10 && node->field_14 == field_14)
            return node;
        node = node->next;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x004c5d80
Record_004c5b85 *Object_004c5b85::fn_004c5d80(int field_04, int field_0c, int field_08)
{
    Record_004c5b85 *node = field_00;
    while (node) {
        if (node->field_04 == field_04 && (!field_08 || node->field_08 == field_08 || !node->field_08) && (!field_0c || node->field_0c == field_0c || !node->field_0c))
            return node;
        node = node->next;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x004c5dbf
void Object_004c5b85::fn_004c5dbf(Record_004c5b85 *node)
{
    if (node) {
        Record_004c5b85 *current = field_00;
        if (node == current) {
            field_00 = current->next;
            delete node;
        } else {
            while (current) {
                if (node == current->next) {
                    current->next = node->next;
                    delete node;
                }
                current = current->next;
            }
        }
    }
}

// HYPOTHESIS: the argument points to two ints, an id and the value that replaces it; the int
// parameter and the cast keep the declared symbol.
// FUNCTION: STARFLEETOP 0x004c5df6
bool Record_004c5b85::fn_004c5df6(int a)
{
    int *out = (int *)a;
    if (out[1] == field_04
        && (!field_08 || (field_08 == 1) == (unsigned char)fn_0046a9f3())
        && (!field_0c || (field_0c == 1) == fn_0046a9e2())) {
        out[0] = field_10;
        out[1] = field_14;
        return true;
    }
    return false;
}

// HYPOTHESIS: a member of the record; the argument points to a 32-byte block.
// FUNCTION: STARFLEETOP 0x004c5e52
bool Record_004c5b85::fn_004c5e52(int *out)
{
    // HYPOTHESIS: the cast; the original zero-extends the char result.
    if (fn_0046a75b(field_04)
        && (!field_08 || (field_08 == 1) == (unsigned char)fn_0046a9f3())
        && (!field_0c || (field_0c == 1) == fn_0046a9e2())) {
        memset(out, 0, 32);
        out[0] = field_10;
        out[1] = field_14;
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x004c5ebf
bool Object_004c5b85::fn_004c5ebf(int field_04, int field_10, int field_0c, int field_08, int field_14)
{
    Record_004c5b85 *node = new Record_004c5b85(field_04, field_10, field_0c, field_08, field_14);
    if (!node) return false;
    node->next = this->field_08;
    this->field_08 = node;
    return true;
}

// HYPOTHESIS: the object is an Object_004c5b85; its third list holds messages to post.
// FUNCTION: STARFLEETOP 0x004c5f0a
void __fastcall fn_004c5f0a(void *self)
{
    Object_004c5b85 *object = (Object_004c5b85 *)self;
    if (!object->field_0c) {
        for (Record_004c5b85 *node = object->field_08; node; node = node->next) {
            c_0046aa10_message msg;
            if (node->fn_004c5e52((int *)&msg))
                fn_0046aa2b(&msg);
        }
    }
}

#include "unsorted/KeyName_00854220.h"




extern KeyName_00854220 g_00854220[];
// FUNCTION: STARFLEETOP 0x004c5f52
int fn_004c5f52(unsigned char *text)
{
    for (int i = 0; *g_00854220[i].name; i++)
        if (!stricmp((char *)text, g_00854220[i].name))
            return g_00854220[i].code;
    return *text;
}

// HYPOTHESIS: the two-byte buffer a code without a name is returned in.
extern char g_00925490[];
// FUNCTION: STARFLEETOP 0x004c5f98
int fn_004c5f98(int code)
{
    for (int i = 0; *g_00854220[i].name; i++)
        if (code == g_00854220[i].code)
            return (int)g_00854220[i].name;
    g_00925490[0] = code;
    g_00925490[1] = 0;
    return (int)g_00925490;
}

// HYPOTHESIS: a second table of the same layout.
extern KeyName_00854220 g_008543c0[];
// FUNCTION: STARFLEETOP 0x004c5fdb
int fn_004c5fdb(unsigned char *text)
{
    for (int i = 0; *g_008543c0[i].name; i++)
        if (!stricmp((char *)text, g_008543c0[i].name))
            return g_008543c0[i].code;
    return *text;
}
