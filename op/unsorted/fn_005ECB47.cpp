#include <string>
#include <stdio.h>
#include <string.h>
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"

void fn_004d3306( long arg1 );

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
    reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// FUNCTION: STARFLEETOP 0x005ecb7a
// FUNCTION: STARFLEETOP 0x005ecb47
std::string g_00c393b0 = "Briefing_Timer_A";
// FUNCTION: STARFLEETOP 0x005ecbe0
// FUNCTION: STARFLEETOP 0x005ecbad
std::string g_00c39398 = "Briefing_Timer_B";

// HYPOTHESIS: an unnamed class holding a string and the value fn_005eccfd returns (-2 until then);
// neither the exe nor the symbol table names it.
class fn_005eccbb_Object
{
public:
    fn_005eccbb_Object();
    long fn_005eccfd();
    void fn_005ecc09(char *buffer);
    void fn_005ecde8();

    std::string field_0;
    long field_10;
};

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

// HYPOTHESIS: keeps the pre-briefing's file name and logs it with the two timer names.
// FUNCTION: STARFLEETOP 0x005ecde8
void fn_005eccbb_Object::fn_005ecde8()
{
    char buffer[20];
    fn_005ecc09( buffer );
    if ( buffer )
    {
        fn_004d3306( (long)buffer );
        fn_004d3306( (long)g_00c393b0.c_str() );
        fn_004d3306( (long)g_00c39398.c_str() );
    }
    field_0 = buffer;
}
