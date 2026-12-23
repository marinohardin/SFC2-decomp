#ifndef TNETMSG_KCREATEPPDFIRE_H
#define TNETMSG_KCREATEPPDFIRE_H

#include "unsorted/tNetMsg_kCreateDirect.h"

// The vtable is at 0x00797214. Its RTTI lists tNetMsg_kCreateDirect as the base, and its first slot
// is that class's mGetMap (0x004197b3), so the message has the same fields and map.
struct tNetMsg_kCreatePPDFire: public tNetMsg_kCreateDirect
{
};

#endif
