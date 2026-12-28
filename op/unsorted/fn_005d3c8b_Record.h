//	fn_005d3c8b_Record.h: a string and two bytes, the view 0x005d3c8b is claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d3c8b_Record_h
#define fn_005d3c8b_Record_h 1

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

#endif	// fn_005d3c8b_Record_h
