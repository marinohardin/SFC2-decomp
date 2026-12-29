//	C_0060e11e.h: the object 0x0060e11e returns, shared with the unit of 0x0052a2b5.

#if !defined( C_0060e11e_h )
#define C_0060e11e_h

class C_0052a2b5;

class C_0060e11e
{
public:
    C_0052a2b5 *fn_0052a2b5(int team);

    // HYPOTHESIS: 0x0045bed7 reads these; m_04 is a std::string (its pointer is at +0x08, with
    // the _Nullstr test of c_str), left as bytes so that this header does not need <string>.
    char m_00[4];
    char m_04[0x10];
    char m_14[0x44 - 0x14];
    int m_44;
    char m_48[0x68 - 0x48];
    int m_68; // HYPOTHESIS: a count; 0x00462150 adds one ship strength for each
    char m_6c[0x88 - 0x6c];
    int m_88;
    // HYPOTHESIS: a std::vector of 0x2c-byte elements at +0x8c (0x00462b0d walks it), left as
    // plain members so that this header does not need <vector>; 0x004747b7 indexes its first.
    char m_8c[4];
    char (*m_90)[0x2c];
    char m_94[0x9c - 0x94];
};

#endif // C_0060e11e_h
