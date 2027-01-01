#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include "unsorted/tCurrentTime.h"
#include "unsorted/fn_005e89fd_layout.h"

// FUNCTION: STARFLEETOP 0x005c7eac
bool __fastcall fn_005c7eac(char* param_1)
{
    return *(long*)(param_1 + 0xc) > -1;
}

// HYPOTHESIS: tCurrentTime's own accessors at these addresses; the class header has no names for them.
// MATCH-ONLY: 0x005c7f5d is declared first; the other order swaps the two calls of 0x005c7eb6.
long __fastcall fn_005c7f5d(tCurrentTime* param_1);
long __fastcall fn_005c7fb7(tCurrentTime* param_1);
long __fastcall fn_005e8f25(tCurrentTime* param_1);

// FUNCTION: STARFLEETOP 0x005c7eb6
// 0x005e8f25 is claimed on fn_005e89fd_layout, which shares the getter.
std::string tCurrentTime::fn_005c7eb6()
{
    std::stringstream stream;
    stream << fn_005c7f5d(this) + fn_005c7fb7(this) << "." << fn_0055f269() % (long)((fn_005e89fd_layout*)this)->fn_005e8f25();
    return stream.str();
}

// FUNCTION: STARFLEETOP 0x005c7f5d
long __fastcall fn_005c7f5d(tCurrentTime* param_1)
{
    long divisor = fn_005e8f25(param_1);
    if (divisor == 0)
    {
        divisor = 1;
    }
    return param_1->fn_0055f269() / divisor;
}

// HYPOTHESIS: really a tCurrentTime member taking one stack argument; tCurrentTime.h (outside
// this lane) has no declaration for it, so a free function stands in.
long __fastcall fn_005c7fbb(tCurrentTime* param_1, long param_2);

// MATCH-ONLY: a __fastcall function passes a struct argument on the stack, which gives the call
// of the __thiscall member 0x005c7fbb under the one symbol it has.
struct fn_005c7fbb_index
{
    long value;
};
typedef long (__fastcall* fn_005c7fbb_member)(tCurrentTime*, fn_005c7fbb_index);

// HYPOTHESIS: the original pushes the index before it loads ecx at both calls of 0x005c7fbb, as a
// __thiscall member call does, and keeps the object in edi and the index in esi; this build has the
// two loads and the two registers the other way round.
// FUNCTION: STARFLEETOP 0x005c7f7c
long __fastcall fn_005c7f7c(tCurrentTime* param_1)
{
    fn_005c7fbb_index i;
    i.value = 0;
    do
    {
        fn_005c7f5d(param_1);
        ((fn_005c7fbb_member)fn_005c7fbb)(param_1, i);
        if (fn_005c7f5d(param_1) <= ((fn_005c7fbb_member)fn_005c7fbb)(param_1, i))
        {
            break;
        }
    } while (++i.value < 3);
    return i.value;
}

// FUNCTION: STARFLEETOP 0x005c7fb3
long __fastcall fn_005c7fb3(char* param_1)
{
    return *(long*)(param_1 + 0x18);
}

// FUNCTION: STARFLEETOP 0x005c7fb7
long __fastcall fn_005c7fb7(tCurrentTime* param_1)
{
    return *(long*)((char*)param_1 + 0x1c);
}

// FUNCTION: STARFLEETOP 0x005c7fbb
// MATCH-ONLY: the original is a __thiscall member (one stack argument, ret 4); a free
// __fastcall function is the closest this unit can write until tCurrentTime.h declares it.
long __fastcall fn_005c7fbb(tCurrentTime* param_1, long param_2)
{
    return *(long*)((char*)param_1 + 0x20 + param_2 * 4);
}

// FUNCTION: STARFLEETOP 0x005c7fc6
// MATCH-ONLY: the original is a tAIOfficer member taking one float; written as a free
// __fastcall function with a dummy edx argument until the class is declared here.
void __fastcall fn_005c7fc6(char* param_1, int, float param_2)
{
    *(float*)(param_1 + 0xc) = param_2;
}

