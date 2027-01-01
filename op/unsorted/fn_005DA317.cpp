// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

#include "unsorted/tBaseWeapon.h"
#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"

#include <string>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

#include "unsorted/fn_005da4a8_Object.h"
#include "unsorted/tPatch.h"
// The classes are in the two headers; empty lines keep the line numbers.
#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global whose destructor is the empty one at 0x004bd431.
void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005da30b
void fn_005da30b()
{
	atexit(fn_004bd431);
}



















void fn_005da502(int a, int b, int c, int d, int e, fn_005da4a8_Object* object);
int fn_006c99b0(int, const char*, int, void (*)(int, int, int, int, int, fn_005da4a8_Object*), int, fn_005da4a8_Object*);
extern int g_008748c0;
extern int g_008748c8;

void __stdcall fn_005da4fa(int);

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}





















// FUNCTION: STARFLEETOP 0x005da317
tPatch::tPatch(const std::string& param_1) :
    field_00(false),
    field_01(false),
    field_02(false),
    field_28(param_1)
{
    // MATCH-ONLY: 0x005da4fa is claimed as a free function; the original passes a member.
    union { void (__stdcall *plain)(int); void (tPatch::*member)(unsigned long); } callback;
    callback.plain = fn_005da4fa;
    field_3c = new tHeartbeatTimer;
    field_40 = new tMemberCallback<tPatch,unsigned long>(this, callback.member);
}

// FUNCTION: STARFLEETOP 0x005da3d9
fn_005da4a8_Object::~fn_005da4a8_Object()
{
    delete field_40;
    field_40 = 0;
    delete field_3c;
    field_3c = 0;
}

// FUNCTION: STARFLEETOP 0x005da44a
void fn_005da4a8_Object::fn_005da44a()
{
    if (!fn_006c99b0(g_008748c0, field_28.c_str(), g_008748c8, fn_005da502, 0, this))
        throw;
    field_3c->fn_005da44a_slot1(50, 50, field_40, 0);
    field_38 = timeGetTime();
}

// HYPOTHESIS: the table's first byte is its bank count; 0x004d77ec loops up to it. The class
// declares no members yet, so the byte is read through this.
// FUNCTION: STARFLEETOP 0x005da49d
unsigned char fn_004d77ec_type::fn_005da49d()
{
    return *(unsigned char*)this;
}

#include "unsorted/fn_005da4a0_owner.h"







// FUNCTION: STARFLEETOP 0x005da4a0
unsigned char fn_005da4a0_owner::fn_005da4a0()
{
	return m_01;
}

// HYPOTHESIS: probably a getter of the same table as 0x005da49d; only the byte at offset 2 is
// known, and no class evidence ties it there.
// FUNCTION: STARFLEETOP 0x005da4a4
unsigned char __fastcall fn_005da4a4(unsigned char* param_1)
{
    return param_1[2];
}

// HYPOTHESIS: the parameter types; the first two are flags and the third and fifth are C
// strings, passed on as int by 0x005da502.
// FUNCTION: STARFLEETOP 0x005da4a8
void fn_005da4a8_Object::fn_005da4a8(int a, int b, int c, int d, int e)
{
    if (a)
        field_01 = true;
    if (b)
        field_02 = true;
    field_04 = (const char*)c;
    field_14 = (const char*)e;
    field_00 = true;
    field_24 = d;
}

void fn_006c9f40();

// HYPOTHESIS: the one stack argument the original pops is unused; its type is not known.
// FUNCTION: STARFLEETOP 0x005da4fa
void __stdcall fn_005da4fa(int)
{
    fn_006c9f40();
}

// FUNCTION: STARFLEETOP 0x005da502
void fn_005da502(int a, int b, int c, int d, int e, fn_005da4a8_Object* object)
{
    object->fn_005da4a8(a, b, c, d, e);
}
