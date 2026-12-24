#ifndef FN_00402BB6_ISTREAM_H
#define FN_00402BB6_ISTREAM_H

#include <istream>

// HYPOTHESIS: the class stands in for basic_istream<char>.
class fn_00402bb6_Istream : public virtual std::ios
{
public:
    bool fn_00403eda(bool noskip);
    fn_00402bb6_Istream& fn_00402bb6(char* _S, long _N, char _D);
    long _Chcount;
};

#endif
