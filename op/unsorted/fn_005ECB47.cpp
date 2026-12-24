#include <string>
#include <stdio.h>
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
