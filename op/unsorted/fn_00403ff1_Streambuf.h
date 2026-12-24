//	fn_00403ff1_Streambuf.h: shared by unsorted/fn_00403000.cpp and unsorted/fn_00405000.cpp.
#ifndef fn_00403ff1_Streambuf_h
#define fn_00403ff1_Streambuf_h 1

#include <streambuf>

// HYPOTHESIS: the library's streambuf::sbumpc instance, written on a stand-in class derived
// from the stream buffer so that it reaches its protected members.
class fn_00403ff1_Streambuf : public std::streambuf
{
public:
    int_type fn_00403ff1();
};

#endif // fn_00403ff1_Streambuf_h
