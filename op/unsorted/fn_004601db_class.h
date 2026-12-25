//	fn_004601db_class.h: the view of the campaign selector state that 0x004601db is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004601db_class_h
#define fn_004601db_class_h 1

#include <string>

// HYPOTHESIS: the owning class is not identified; the text at +0xac is a std::string
// (assigned through std::string::assign at 0x0040428e).
class fn_004601db_class
{
public:
    std::string fn_004601db(const std::string &arg);
    std::string fn_00460216(const std::string &arg);

    char pad_000[0xac];
    std::string m_ac;
};

#endif	// fn_004601db_class_h
