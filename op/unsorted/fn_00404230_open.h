//	fn_00404230_open.h: the library's basic_filebuf<char>::open (0x00404230).
// Evidence:  the SDK's libraries; claimed in unsorted/fn_00404000.cpp, which defines it itself

#if !defined( fn_00404230_open_h )
#define fn_00404230_open_h

#include <fstream>
#include "unsorted/fn_00404230_Obj.h"

fn_00404230_Item* fn_0074c69d(unsigned long a, unsigned long b);

// MATCH-ONLY: written as the unit that claims it writes it, so that the copies the including units
// compile equal the original's rather than the header's. The
// functions it calls are reached by the names they are claimed under.
template<> inline std::filebuf* std::filebuf::open(const char* _S, std::ios_base::openmode _M)
{
    fn_00404230_Obj* self = (fn_00404230_Obj*)this;
    if (self->m50 == 0) {
        fn_00404230_Item* p = fn_0074c69d((unsigned long)_S, _M);
        if (p != 0) {
            self->fn_0040499a(p, 1);
            self->fn_00404a0c();
            return this;
        }
    }
    return 0;
}

#endif
