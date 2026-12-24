//	tBasicFileCRTNamespace__tBasicFileCRT.h
//
//	tBasicFileCRT, a file read through the C library.
//
#if !defined( tBasicFileCRTNamespace__tBasicFileCRT_h )
#define tBasicFileCRTNamespace__tBasicFileCRT_h

#include <windows.h>
#include <stdio.h>
#include "Tiger/tbasicfile.h"

void _DoneNewBasicFileCRT();

namespace tBasicFileCRTNamespace {

// RTTI base tBasicFile, vftable 0x007b7878. The destructor (0x0066d5b0) closes the stream.
class tBasicFileCRT : public tBasicFile {
public:
    tBasicFileCRT();
    virtual ~tBasicFileCRT();
    void* scalar_deleting_destructor(unsigned char flags);
    virtual unsigned char mOpenForRead(const char* name);
    virtual unsigned char mOpenForWrite(const char* name);
    virtual unsigned char mClose();
    virtual unsigned char mIsOpen();
    virtual unsigned char mEOF();
    virtual unsigned long mRead(void* buf, unsigned long n);
    virtual unsigned long mWrite(const void* buf, unsigned long n);
    virtual unsigned long mFilePos();
    virtual unsigned long mFileSize();
    virtual unsigned char mSeekSet(long pos);
    virtual unsigned char mSeekCur(long pos);
    virtual unsigned char mSeekEnd(long pos);

    // The exe folds this with _InitNewBasicFileCRT (same body, same address).
    static unsigned char mInit(unsigned char useModuleDir);

    // HYPOTHESIS: the shutdown entry point reaches the private flag as a friend; the exe
    // gives no class member for it.
    friend void ::_DoneNewBasicFileCRT();

private:
    FILE* mFile; // +0x04

    // Names from the exe's symbols (private statics); the array length is from the
    // GetModuleFileNameA call that fills it.
    static unsigned char fInitialized;
    static char fStartDir[MAX_PATH];
};

}

// _NewBasicFileCRT (0x0066d480) allocates 8 bytes: the vftable pointer and the handle.
typedef char tBasicFileCRTNamespace_tBasicFileCRT_size_is_0x8[ sizeof( tBasicFileCRTNamespace::tBasicFileCRT ) == 0x8 ? 1 : -1 ];

#endif
