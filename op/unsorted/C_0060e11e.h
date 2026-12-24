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
    char m_48[0x88 - 0x48];
    int m_88;
    char m_8c[4];
    // HYPOTHESIS: an array of 0x2c-byte entries; 0x004747b7 takes the address of one by index.
    char (*m_90)[0x2c];
};

#endif // C_0060e11e_h
