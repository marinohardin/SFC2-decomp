//	C_0052a2b5.h: the team record 0x0052a2b5 returns.

#if !defined( C_0052a2b5_h )
#define C_0052a2b5_h

#include <string>

#include "unsorted/tStrength.h"

// HYPOTHESIS: the object 0x0060e11e returns; 0x0060cb1b looks a team up in it through
// 0x0052a2b5 and reads the record's +0x184. 0x0045b97d also reads +0x1c and +0x188.
// 0x0057fd15 fills a tTeamInfo from +0x14 to +0x54, which gives those members' types.
class C_0052a2b5
{
public:
    char m_00[0x14];
    int m_14;
    float m_18;
    int m_1c;
    float m_20;
    bool m_24;
    tStrength m_28;
    int32u m_4c;
    int32u m_50;
    std::string m_54;
    char m_64[0x184 - 0x64];
    int m_184;
    int m_188;
};

#endif // C_0052a2b5_h
