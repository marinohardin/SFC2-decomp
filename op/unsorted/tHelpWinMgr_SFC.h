//	tHelpWinMgr_SFC.h: tHelpWinMgr_SFC, the help window manager, with its frame and browser.
// Evidence:  class (RTTI: tHelpWinMgr_SFC is a tHelpWinMgr_Base, vftables 0x007a37f8 and
// 0x007a3818; tHelpWinMgr_SFC::tFrame is a tObjBase, vftable 0x007a38ec;
// tHelpWinMgr_SFC::tMyBrowser is a tBrowser, vftable 0x007a3838; original file unknown)

#ifndef tHelpWinMgr_SFC_h
#define tHelpWinMgr_SFC_h 1

#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tBrowser.h"

// HYPOTHESIS: the member names, types and the buffer size; the base holds no data.
class tHelpWinMgr_Base
{
public:
    virtual ~tHelpWinMgr_Base();	// inline, in tHelpWinMgr_SFC.cpp
};

class tBasicFile;

class tHelpWinMgr_SFC : public tHelpWinMgr_Base
{
public:
    // The browser the frame holds: 0x004c56d1 allocates 0xb4 bytes, runs tBrowser's
    // constructor and stores this class's vftable. Its destructor 0x004c578b is a jump to
    // tBrowser's (0x0068b050); its deleting destructor is 0x004c576f.
    class tMyBrowser : public tBrowser
    {
    public:
        // No destructor is declared: 0x004c578b is the compiler's, a bare jump to tBrowser's.
        // 0x004c56b9: hands the four values on to tObjBase's slot 9 (0x0067cc70).
        virtual void vfunction9( int left, int top, int right, int bottom );
        // HYPOTHESIS: 0x004c5615 (two arguments); tFrame's 0x004c5af7 calls it on its browser
        // with its first argument and a rectangle 300 wide. The first argument is the page's
        // text, used as a const char *; true when the text gave a page.
        bool fn_004c5615( int param_1, const tRect *rect );
    };

    // The frame the browser is shown in. Object size 0x68 (the analysis's estimate; the
    // constructor sets +0x60 and +0x64).
    class tFrame : public tObjBase
    {
    public:
        // 0x004c56d1 (ret 4): keeps the value given at +0x64, creates the browser, keeps it at
        // +0x60 and makes it a child (slot 5, 0x0067d4d0).
        // HYPOTHESIS: the value is the manager; 0x004c5b33 calls its slot 6 (+0x18).
        tFrame( tHelpWinMgr_SFC *param_1 );
        virtual ~tFrame();	// 0x004c5790; the deleting form is 0x004c5753
        virtual void vfunction8( const tRect *area );	// 0x004c57d4
        virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x004c5b33
        virtual tRect vfunction34( tRect r );	// 0x004c59f9
        // HYPOTHESIS: 0x004c5ad6 hands the rectangle's four corners to slot 9 (+0x20), each
        // widened to an int.
        void fn_004c5ad6( const tRect *rect );
        // HYPOTHESIS: 0x004c5af7 (three arguments): builds a rectangle from the second and
        // third (left = second - 150, 300 wide) and calls the browser's fn_004c5615 with the
        // first and the rectangle.
        bool fn_004c5af7( int param_1, int param_2, int param_3 );

        tMyBrowser *field_60;
        tHelpWinMgr_SFC *field_64;
    };

    tHelpWinMgr_SFC();
    virtual ~tHelpWinMgr_SFC();
    // The slots follow vftable 0x007a37f8 (seven, the destructor first). HYPOTHESIS: the
    // signatures; 0x004c5b33 shows only that slot 6 takes no arguments.
    virtual unsigned char fn_004c5328();
    virtual void fn_004c533a();
    virtual void fn_0054f395();
    virtual bool fn_004c5366( const char *name, int x, int y );
    virtual bool fn_004c54b5( const tString &text, int x, int y );
    virtual void fn_004c55d9();

    // 0x004c5328 stores the result of tBasicFile::mNewBasicFile here.
    tBasicFile *m04;
    // 0x004c5366 constructs the frame at 0x004c56d1 and stores it here.
    tFrame *m08;
    char m0c;
    char m0d[260];
};

typedef char tHelpWinMgr_SFC_tFrame_size_is_0x68[ sizeof( tHelpWinMgr_SFC::tFrame ) == 0x68 ? 1 : -1 ];
typedef char tHelpWinMgr_SFC_tMyBrowser_size_is_0xb4[ sizeof( tHelpWinMgr_SFC::tMyBrowser ) == 0xb4 ? 1 : -1 ];

#endif	// tHelpWinMgr_SFC_h
