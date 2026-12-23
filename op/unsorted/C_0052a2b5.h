//	C_0052a2b5.h: the team record 0x0052a2b5 returns.

#if !defined( C_0052a2b5_h )
#define C_0052a2b5_h

// HYPOTHESIS: the object 0x0060e11e returns; 0x0060cb1b looks a team up in it through
// 0x0052a2b5 and reads the record's +0x184. 0x0045b97d also reads +0x1c and +0x188.
class C_0052a2b5
{
public:
    char m_00[0x1c];
    int m_1c;
    char m_20[0x184 - 0x20];
    int m_184;
    int m_188;
};

#endif // C_0052a2b5_h
