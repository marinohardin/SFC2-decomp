#include <string>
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

    std::string field_0;
    long field_10;
};

// FUNCTION: STARFLEETOP 0x005eccbb
fn_005eccbb_Object::fn_005eccbb_Object()
    : field_10(-2)
{
    field_10 = fn_005eccfd();
}
