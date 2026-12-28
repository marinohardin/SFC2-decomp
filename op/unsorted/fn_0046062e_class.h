//	fn_0046062e_class.h: the view of the campaign selector state that 0x0046062e is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046062e_class_h
#define fn_0046062e_class_h 1

#include <string>
#include "unsorted/fn_00460b73_class.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the argument of 0x0046062e; only these calls on it are known.
class fn_0046062e_arg
{
public:
    tCampaignInfo *fn_0060a827();
    std::string fn_005db8d3();
    long fn_005db919();
};

class fn_0046062e_class
{
public:
    void fn_0046062e(fn_0046062e_arg *arg);

    char pad_000[0xec];
    fn_00460b73_class m_ec;
};

#endif	// fn_0046062e_class_h
