//	c_00546337.h: the object whose arrays 0x00546337 and 0x005463cb update, and the argument of the
//	first, shared with the units that call them.

#if !defined( c_00546337_h )
#define c_00546337_h

// HYPOTHESIS: the object behind 0x00546337 keeps two pairs of 25-byte arrays from +0x9c,
// the second of each pair the first clamped against the argument's arrays at +0x25 and
// +0x57; neither class is known.
class c_00546337_arg
{
public:
    char field_0[0x25];
    char field_25[0x19];
    char field_3e[0x57 - 0x3e];
    char field_57[0x19];
};

class c_00546337
{
public:
    void fn_00546337(const c_00546337_arg& param_1);
    void fn_005463cb(float param_1, char param_2);

    char field_0[0x9c];
    char field_9c[0x19];
    char field_b5[0x19];
    char field_ce[0x19];
    char field_e7[0x19];
};

#endif
