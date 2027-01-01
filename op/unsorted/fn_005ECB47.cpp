#include <string>
#include <stdio.h>
#include <string.h>
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"

class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );
void fn_004d3306( long arg1 );

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
    reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ecb1a
void fn_005ecb1a()
{
    atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005ecb2b
tMatrix g_00c393c0;

// HYPOTHESIS: static members of classes not identified (their destructors are guarded).
class g_00c393b0_Owner
{
public:
    static std::string g_00c393b0;
};

class g_00c39398_Owner
{
public:
    static std::string g_00c39398;
};

// FUNCTION: STARFLEETOP 0x005ecb86
// FUNCTION: STARFLEETOP 0x005ecb7a
// FUNCTION: STARFLEETOP 0x005ecb47
std::string g_00c393b0_Owner::g_00c393b0 = "Briefing_Timer_A";
// FUNCTION: STARFLEETOP 0x005ecbec
// FUNCTION: STARFLEETOP 0x005ecbe0
// FUNCTION: STARFLEETOP 0x005ecbad
std::string g_00c39398_Owner::g_00c39398 = "Briefing_Timer_B";

#include "unsorted/fn_005eccbb_Object.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.












// HYPOTHESIS: the file name of the side's pre-briefing, from a letter for the value at +0x10.
// FUNCTION: STARFLEETOP 0x005ecc09
void fn_005eccbb_Object::fn_005ecc09(char *buffer)
{
    char letter;
    switch (field_10)
    {
    case 0: letter = 'F'; break;
    case 1: letter = 'K'; break;
    case 2: letter = 'R'; break;
    case 3: letter = 'L'; break;
    case 4: letter = 'H'; break;
    case 5: letter = 'G'; break;
    case 6: letter = 'I'; break;
    case 7: letter = 'Z'; break;
    case 16: letter = 'O'; break;
    case 8: letter = 'X'; break;
    case 9: letter = 'Y'; break;
    case 10: letter = 'P'; break;
    case 11: letter = 'T'; break;
    case 12: letter = 'B'; break;
    case 13: letter = 'S'; break;
    case 14: letter = 'W'; break;
    case 15: letter = 'C'; break;
    default: return;
    }
    sprintf(buffer, "%c_%s", letter, "PreBriefing");
}

// FUNCTION: STARFLEETOP 0x005eccbb
fn_005eccbb_Object::fn_005eccbb_Object()
    : field_10(-2)
{
    field_10 = fn_005eccfd();
}

// HYPOTHESIS: the number the campaign character's FUN_0042aa2b returns.
// FUNCTION: STARFLEETOP 0x005eccfd
long fn_005eccbb_Object::fn_005eccfd()
{
    // MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
    return reinterpret_cast<fn_0042a480_object&>(
        reinterpret_cast<tAccessPointer<int, int>*>( &gObject_0092deb4->fn_004d16b2() )->operator*() ).FUN_0042aa2b();
}

// HYPOTHESIS: hands the pre-briefing's file name and the two timer names to 0x004d3278, as
// 0x005eca87 does an ending's, and keeps the file name.
// FUNCTION: STARFLEETOP 0x005ecd58
void fn_005eccbb_Object::fn_005ecd58()
{
    char buffer[20];
    fn_005ecc09( buffer );
    if ( buffer )
    {
        fn_004d3278( (long)buffer, 0, 0, 0, 0, 800, 600 );
        fn_004d3278( (long)g_00c393b0_Owner::g_00c393b0.c_str(), 0, 0, 0, 0, 800, 600 );
        fn_004d3278( (long)g_00c39398_Owner::g_00c39398.c_str(), 0, 0, 0, 0, 800, 600 );
    }
    field_0 = buffer;
}

// HYPOTHESIS: keeps the pre-briefing's file name and logs it with the two timer names.
// FUNCTION: STARFLEETOP 0x005ecde8
void fn_005eccbb_Object::fn_005ecde8()
{
    char buffer[20];
    fn_005ecc09( buffer );
    if ( buffer )
    {
        fn_004d3306( (long)buffer );
        fn_004d3306( (long)g_00c393b0_Owner::g_00c393b0.c_str() );
        fn_004d3306( (long)g_00c39398_Owner::g_00c39398.c_str() );
    }
    field_0 = buffer;
}
