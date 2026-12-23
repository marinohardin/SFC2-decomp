#ifndef TSFCTEXMGR_H
#define TSFCTEXMGR_H

// HYPOTHESIS: tSFCTexMgr and tSFCTexMgrEx are declared here only until their own units land.
#include "dmp3d/common/texBmp.h"

struct tSFCTexMgrEntry
{
    char m00;
    char pad01[3];
    int m04;
    tTexBmp* m08;
    char m0c;
    char pad0d[3];
    int m10;
};

class tSFCTexMgr
{
public:
    // MATCH-ONLY: the original inlined this constructor into tSFCTexMgrEx's.
    __forceinline tSFCTexMgr()
    {
        tSFCTexMgrEntry* p = m_entries;
        int n = 0x1000;
        do
        {
            p->m00 = 0;
            p->m04 = 0;
            p->m08 = 0;
            p->m0c = 0;
            p->m10 = 0;
            p++;
        } while (--n != 0);
    }
    virtual ~tSFCTexMgr();
    tSFCTexMgrEntry m_entries[0x1000];
};

// FUNCTION: STARFLEETOP 0x0040ee2a
// FUNCTION: STARFLEETOP 0x0040eed6
inline tSFCTexMgr::~tSFCTexMgr()
{
}

class tSFCTexMgrEx : public tSFCTexMgr
{
public:
    tSFCTexMgrEx();
    virtual ~tSFCTexMgrEx();
    // HYPOTHESIS: vfunction2 releases a texture handle; vfunction3 loads a texture by name.
    virtual int vfunction2(int handle);
    virtual int vfunction3(char *name, char param_2, char param_3, int param_4);
    virtual void vfunction4(int handle);
    virtual char vfunction5(int handle);
};

class tTexMgrBmp;
class tZipInfoMgr;

// The texture handle table built at 0x006a0490 (0x1000 slots; a handle is the index + 1), with its
// members by their SDK symbols. The list pointer (0x00c7c118) is a protected static member, so the
// managers that read it are declared friends here. No vtable.
class tTexMgr
{
    friend class tSFCTexMgr;
    friend class tSFCTexMgrEx;
public:
    tTexMgr(int param_1);                     // 0x006a0490
    ~tTexMgr();                               // 0x006a04d0
    unsigned char mInit(const char *zipName); // 0x006a0570: the slots, and the archive when named
    void mDone();                             // 0x006a0770
    int mNewTexBmp(const char *name);
    void mDeleteTexBmp(int handle);
    tTexBmp* mIDToTexBmp(int handle);
protected:
    tTexMgrBmp* m0000[0x1000];
    tTexMgr* m4000;                           // the next table of fList
    int m4004;                                // the constructor's argument
    tZipInfoMgr* m4008;

    static tTexMgr* fList;
};

// HYPOTHESIS: nothing past +0x4008 is used by any method, and the one table is a global.
typedef char tTexMgr_size_is_0x400c[sizeof(tTexMgr) == 0x400c ? 1 : -1];

#endif
