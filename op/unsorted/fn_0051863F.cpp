// Unit:      unsorted/fn_0051863F.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

// FUNCTION: STARFLEETOP 0x0051863f
// MATCH-ONLY: the original is a __thiscall member (three stack arguments, ret 0xc); written as a
// free __fastcall function with a dummy edx argument until its class is declared.
char* __fastcall fn_0051863f(char* param_1, int, long param_2, float param_3, float param_4)
{
    fn_005248bf(param_3, param_4);
    *(long*)(param_1 + 4) = param_2;
    *(float*)(param_1 + 8) = 0.0f;
    return param_1;
}
