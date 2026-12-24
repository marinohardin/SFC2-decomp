extern char *data_00853910[];
extern char data_00924f58[];
void __cdecl fn_007364c0(char *, const char *);

// FUNCTION: STARFLEETOP 0x004be81f
void __cdecl fn_004be81f(int value)
{
    if (value > -2 && value < 18)
        fn_007364c0(data_00924f58, data_00853910[value]);
    else
        data_00924f58[0] = 0;
}

// HYPOTHESIS: fields are named for offsets observed in 0x004bea49.
class t_004bea49 {
public:
    char pad_00[8];
    float field_08;
    float field_0c;
    char pad_10[12];
    char field_1c;
    char pad_1d[3];
    double field_20;
    char field_28;
    char field_29;
    void fn_004bea49();
};
extern double data_00c7c148;

// FUNCTION: STARFLEETOP 0x004bea49
void t_004bea49::fn_004bea49()
{
    field_28 = 0;
    field_29 = 0;
    field_1c = 0;
    if (field_08 != 0.0f)
        field_28 = 1;
    if (field_0c != 0.0f)
        field_29 = 1;
    field_20 = data_00c7c148;
}

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: a factory for tVarButtonGroup; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004beaba
tVarButtonGroup *fn_004beaba()
{
	return new tVarButtonGroup;
}
