#include <string.h>

// HYPOTHESIS: a record ordered by the name at its start, ignoring case; neither the exe nor the
// symbol table names the class.
class fn_004635ea_Object
{
public:
    bool operator<(const fn_004635ea_Object& other) const;

    char m00[1];    // HYPOTHESIS: the name's length is not shown
};

// FUNCTION: STARFLEETOP 0x004635ea
bool fn_004635ea_Object::operator<(const fn_004635ea_Object& other) const
{
    return stricmp(m00, other.m00) < 0;
}
