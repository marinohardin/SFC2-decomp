#ifndef FN_00403FF1_STREAMBUF_H
#define FN_00403FF1_STREAMBUF_H

#include <streambuf>

// HYPOTHESIS: the library's streambuf::sbumpc instance, written on a stand-in class derived
// from the stream buffer so that it reaches its protected members.
class fn_00403ff1_Streambuf : public std::streambuf
{
public:
    int_type fn_00403ff1();
};

#endif
