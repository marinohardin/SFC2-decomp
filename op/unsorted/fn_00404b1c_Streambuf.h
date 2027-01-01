//	fn_00404b1c_Streambuf.h: reaches the library stream buffer's _Init (0x00404b1c, unsorted/fn_00404000.cpp).
// Evidence:  calls (declared here because several units use it)

#ifndef fn_00404b1c_Streambuf_h
#define fn_00404b1c_Streambuf_h 1

#include <streambuf>

// Called, never emitted outside its own unit.
template<> void std::streambuf::_Init();

// MATCH-ONLY: _Init is protected in the library's header; the game's wide buffers share the narrow one.
class fn_00404b1c_Streambuf : public std::streambuf
{
public:
    __forceinline void fn_init() { _Init(); }
};

#endif	// fn_00404b1c_Streambuf_h
