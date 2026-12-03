#include <string>

// HYPOTHESIS: a record of a string and two flags; no symbol names the class.
class fn_005d3c8b_Record
{
public:
    fn_005d3c8b_Record(const std::string& name, bool flag10, bool flag11);

    std::string m00;
    bool m10;
    bool m11;
};

// FUNCTION: STARFLEETOP 0x005d3c8b
fn_005d3c8b_Record::fn_005d3c8b_Record(const std::string& name, bool flag10, bool flag11)
    : m00(name), m10(flag10), m11(flag11)
{
}
