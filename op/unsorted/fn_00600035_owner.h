//	fn_00600035_owner.h: the class two creator callbacks of the player relay are claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00600035_owner_h
#define fn_00600035_owner_h 1

#include "Common/Thread/Optex.h"

class tMetaClientCreator;

// HYPOTHESIS: the owner class is not recovered; it holds a tOptex at +0xb8.
class fn_00600035_owner {
public:
    char pad[0xb8];
    tOptex m_b8;
    void fn_00600035(tMetaClientCreator **out);
    void fn_00600094(tMetaClientCreator **out);
};

#endif // fn_00600035_owner_h
