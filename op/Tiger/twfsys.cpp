// Tiger/twfsys.cpp

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the trees' single-element erases are called, never emitted here
#define TCOOKIEMANAGER_OUT_OF_LINE_RESOLVE	// MATCH-ONLY: 0x006340b0 calls mResolve (0x00636ad0)
#define TWVOLUME_CONSTRUCTOR	// MATCH-ONLY: Tiger/tFSSession.h has the reason
#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tFSCookiePart.h"
// eSpecialDir (Tiger/tFileSession.h) and twFileSystemPart (Tiger/tFSSession.h) are declared in
// headers, as the exe's global part instance needs the class too. The values 4 to 6 of the enum
// are the ones mGetSpecialDir tests.
template<> tCountMap<tPath,twPath,std::less<tPath> >::iterator tCountMap<tPath,twPath,std::less<tPath> >::end( void );	// unsorted/twPath.cpp












tPath WinParsePath(tSession session, tString &path);
tDir WinParseDir(tSession session, tString &path);
tVolume WinParseVolume(tSession session, tString &path);

// HYPOTHESIS: the buffers the volume root is copied into for the system calls; their names are
// not recovered.
extern char g_00c3caec[MAX_PATH];
extern iWideChar g_00c3cbf0[MAX_PATH];

// Specialized in unsorted/fn_00635360.cpp (STARFLEETOP 0x006358e0) and unsorted/fn_00636000.cpp
// (STARFLEETOP 0x00636250).
template<> tVolIterator tCookieManager<tVolIterator,tVolIterParent>::mMake( tVolIterParent &item );
template<> tVolume tCookieManager<tVolume,twVolume>::mMake( twVolume &item );

typedef tFileSystemCookieManager<twVolume,twDir,twPath>	fn_0062e1c0_tManager;

// MATCH-ONLY: tFileSystemCookieManager::mMake for the volume iterator's parent and for a volume
// (STARFLEETOP 0x006354c0, unsorted/fn_00635360.cpp), and tgVolume::mCookie (STARFLEETOP
// 0x00634e50, unsorted/tgVolume.cpp), as mGetVolIterator has them expanded inline.
inline tVolIterator fn_0062e1c0_mMake( fn_0062e1c0_tManager &manager, tVolIterParent &parent )
{
	manager.f_04++;
	return manager.fVolIterCookies.mMake( parent );
}
inline tVolume fn_0062e1c0_mMake( fn_0062e1c0_tManager &manager, twVolume &volume )
{
	manager.f_04++;
	return manager.fVolumeCookies.mMake( volume );
}
inline tVolume fn_0062e1c0_mMakeCall( fn_0062e1c0_tManager &manager, twVolume &volume )
{
	return manager.mMake( volume );
}
// MATCH-ONLY: mCookie is reached through forwarding calls: the original calls tVolume's assignment
// (folded with tCookie's at STARFLEETOP 0x00636080), which the compiler does past its eight levels of
// inline expansion. A call to tCookie's own would tell VC6 before twIORequestQueue::mAdd
// (STARFLEETOP 0x00634810) that it cannot throw, and change that function's unwind states.
inline tVolume fn_0062e1c0_mCookie8( tgVolume &volume, tVolume &cookie )	{ return volume.f_34 = cookie; }
inline tVolume fn_0062e1c0_mCookie7( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie8( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie6( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie7( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie5( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie6( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie4( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie5( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie3( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie4( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie2( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie3( volume, cookie ); }
inline tVolume fn_0062e1c0_mCookie( tgVolume &volume, tVolume &cookie )	{ return fn_0062e1c0_mCookie2( volume, cookie ); }


// MATCH-ONLY: gCopyWideStr (STARFLEETOP 0x0062ff80, below) and gCopyCharStr (STARFLEETOP
// 0x00631930, Tiger/tgfsys.cpp), as mGetVolIterator has them expanded inline.
inline iWideChar *fn_0062e1c0_CopyWideStr( tString &str, iWideChar *buffer )
{
	if ( buffer )
	{
		str.mCopyWideStr( buffer, MAX_PATH );
		return buffer;
	}
	str.mCopyWideStr( g_00c3cbf0, MAX_PATH );
	return g_00c3cbf0;
}
inline char *fn_0062e1c0_CopyCharStr( tString &str, char *buffer )
{
	if ( buffer )
	{
		str.mCopyCharStr( buffer, MAX_PATH );
		return buffer;
	}
	str.mCopyCharStr( g_00c3caec, MAX_PATH );
	return g_00c3caec;
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the volume
// cookie's copy (0x00633e40) stays a call for the narrow mAdd, as in the original; what used that
// budget is not recovered.
inline int fn_0062e1c0_budget( const int *p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// The wide calls come first; the narrow ones run where the system has no wide calls.
// FUNCTION: STARFLEETOP 0x0062e1c0
tVolIterator twFileSystemPart::mGetVolIterator(tSession session)
{
    tVolIterParent parent;
    parent.f_10 = session;
    tVolIterator iter = fn_0062e1c0_mMake(BindPart(tFSCookiePart)->fFSCookies, parent);
    tString root("A:\\");
    fn_0062e1c0_budget((const int *)&iter); fn_0062e1c0_budget((const int *)&iter);
    fn_0062e1c0_budget((const int *)&iter); fn_0062e1c0_budget((const int *)&iter);

    for (int drive = 2; drive + 'A' <= 'Z'; drive++)
    {
        char name[MAX_PATH];
        WCHAR wideName[256];

        root[0] = (char)('A' + drive);
        if (GetVolumeInformationW(fn_0062e1c0_CopyWideStr(root, 0), wideName, 254, NULL, NULL, NULL, NULL, 0))
        {
            tString label(wideName);
            tString volRoot(root);
            if (wideName[0] == 0)
                label = volRoot;
            twVolume volume(label, volRoot);
            volume.f_2c = session;
            tVolume made = fn_0062e1c0_mMake(BindPart(tFSCookiePart)->fFSCookies, volume);
            iter.mAdd(made);
            fn_0062e1c0_mCookie(volume, made);
        }
        else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
        {
            if (GetVolumeInformationA(fn_0062e1c0_CopyCharStr(root, 0), name, 254, NULL, NULL, NULL, NULL, 0))
            {
                tString label(name);
                tString volRoot(root);
                if (name[0] == 0)
                    label = volRoot;
                twVolume volume(label, volRoot);
                volume.f_2c = session;
                tVolume made = fn_0062e1c0_mMakeCall(BindPart(tFSCookiePart)->fFSCookies, volume);
                iter.mAdd(made);
                volume.mCookie(made);
            }
        }
    }
    return iter;
}

// The second test compares the name with the volume's string at +0x6c, its root path.
//
//
// FUNCTION: STARFLEETOP 0x0062e7c0
tVolume twFileSystemPart::mGetNamedVolume(tSession session, tString name)
{
    tVolume volume;
    tVolume result;
    tVolIterator it = mGetVolIterator(session);

    for (volume = it.mFirst(); volume.mValid(); volume = it.mNext(volume))
    {
        if (name.mStrICmp(volume.mGetName()) == 0)
        {
            result = volume;
            break;
        }
        if (name.mStrICmp(BindPart(tFSCookiePart)->fFSCookies.fVolumeCookies.fn_0062e7c0_mResolve(volume).f_6c) == 0)
        {
            result = volume;
            break;
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x0062e9f0
tPath twFileSystemPart::mGetAppPath(tSession session)
{
    tPath path;
    tString cmdLine(GetCommandLineA());

    if (cmdLine[0] == '"')
    {
        tString quoted(cmdLine.mStrChr('"') + 1);
        quoted.mEndStrAt(quoted.mStrChr('"'));
        cmdLine = quoted;
    }
    else
    {
        if (cmdLine.mStrChr(' ') != cmdLine.end())
            cmdLine.mEndStrAt(cmdLine.mStrChr(' '));
        if (cmdLine.mStrChr('\t') != cmdLine.end())
            cmdLine.mEndStrAt(cmdLine.mStrChr('\t'));
        if (cmdLine.mStrChr('\n') != cmdLine.end())
            cmdLine.mEndStrAt(cmdLine.mStrChr('\n'));
    }

    if (cmdLine.mStrLen() > 2 && cmdLine[1] != ':' && cmdLine[0] != '\\' && cmdLine[1] != '\\')
    {
        char dir[512];
        GetCurrentDirectoryA(511, dir);
        tString fullPath(dir);
        if (fullPath.mStrLen() > 1 && fullPath[fullPath.mStrLen() - 1] != '\\')
            fullPath += (iBasicStringElement)'\\';
        fullPath += cmdLine;
        cmdLine = fullPath;
    }

    path = WinParsePath(session, cmdLine);
    return path;
}

// FUNCTION: STARFLEETOP 0x0062ed40
tPath WinParsePath(tSession session, tString &path)
{
    tDir dir = WinParseDir(session, path);
    tPath file = dir.mGetNamedFile(path);

    if (!file.mValid())
        throw "Yow! WinParsePath failed to find the file!";
    return file;
}

// FUNCTION: STARFLEETOP 0x0062ee00
tDir WinParseDir(tSession session, tString &path)
{
    tVolume volume = WinParseVolume(session, path);
    tDir dir = volume.mGetRoot();

    while (path.mStrChr('\\') != path.end())
    {
        tString name(path);
        name.mEndStrAt(name.mStrChr('\\'));
        tDir sub = dir.mGetNamedDir(name);
        if (!sub.mExist())
            break;
        dir = sub;
        tString rest(path);
        tString next(rest.mStrChr('\\') + 1);
        path = next;
    }
    return dir;
}

// MATCH-ONLY: mCookie for WinParseVolume's wide branch, again past the eight levels of inline
// expansion: the original calls the assignment and then tCookie's copy (0x00407c5b), with the rest of
// tVolume's copy expanded, so the chain returns the base class.
inline tCookie fn_0062efe0_mCookie8( tgVolume &volume, tVolume &cookie )	{ volume.f_34 = cookie; return volume.f_34; }
inline tCookie fn_0062efe0_mCookie7( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie8( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie6( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie7( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie5( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie6( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie4( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie5( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie3( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie4( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie2( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie3( volume, cookie ); }
inline tCookie fn_0062efe0_mCookie( tgVolume &volume, tVolume &cookie )	{ return fn_0062efe0_mCookie2( volume, cookie ); }

// Cuts the volume's root off the path: a drive with its backslash, or a network share's leading
// parts. The label the system gives and the root make a twVolume, whose cookie is returned.
// FUNCTION: STARFLEETOP 0x0062efe0
tVolume WinParseVolume(tSession session, tString &path)
{
    tVolume volume;
    tString root;
    char name[MAX_PATH];
    WCHAR wideName[MAX_PATH];

    if (path[1] == ':')
    {
        tString drive(path);
        drive.mEndStrAt(drive.mStrChr('\\') + 1);
        root = drive;
        {
            tString rest(path.mStrChr('\\') + 1);
            drive = rest;
        }
        path = drive;
    }
    else if (path[0] == '\\' && path[1] == '\\')
    {
        tString first(path);
        tString second(first.mStrChr('\\') + 1);
        tString server(second.mStrChr('\\') + 1);
        tString share(server.mStrChr('\\') + 1);
        tString rest(share.mStrChr('\\') + 1);
        first.mEndStrAt(first.mStrChr('\\') + 1);
        second.mEndStrAt(second.mStrChr('\\') + 1);
        server.mEndStrAt(server.mStrChr('\\') + 1);
        share.mEndStrAt(share.mStrChr('\\') + 1);
        first += second;
        first += server;
        first += share;
        root = first;
        path = rest;
    }
    else
        throw "Whoa!  Unknown volume descriptor just got thrown at me!";

    if (GetVolumeInformationW(fn_0062e1c0_CopyWideStr(root, 0), wideName, 254, NULL, NULL, NULL, NULL, 0))
    {
        tString label(wideName);
        tString volRoot(root);
        twVolume made(label, volRoot, fn_kInlineTwin);
        made.f_2c = session;
        volume = fn_0062e1c0_mMake(BindPart(tFSCookiePart)->fFSCookies, made);
        fn_0062efe0_mCookie(made, volume);
    }
    else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
    {
        if (GetVolumeInformationA(fn_0062e1c0_CopyCharStr(root, 0), name, 254, NULL, NULL, NULL, NULL, 0))
        {
            tString label(name);
            tString volRoot(root);
            twVolume made(label, volRoot, fn_kInlineTwin);
            made.f_2c = session;
            volume = fn_0062e1c0_mMake(BindPart(tFSCookiePart)->fFSCookies, made);
            fn_0062e1c0_mCookie8(made, volume);
        }
        else
            throw "Windows hates us.  We cannot win.";
    }
    else
        throw "Windows hates us.  We cannot win.";
    return volume;
}

// The path's full name (twPath +0x7c) is copied, as WinParsePath consumes the string it is given.
// FUNCTION: STARFLEETOP 0x0062f920
tPath twFileSystemPart::mDuplicatePath(tSession session, tPath path)
{
    twPath &source = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.fn_0062f920_mResolve(path);
    tString sourceFullPath(source.f_7c);
    return WinParsePath(session, sourceFullPath);
}

iWideChar *gCopyWideStr(tString &str, iWideChar *buffer);
unsigned char WinResetCWD(void);
bool WinFileOpenDlg(tString &fileName, tString &ext, tString &dirName);

// HYPOTHESIS: the wide counterpart of WinFileOpenDlg (STARFLEETOP 0x00630240), as mFileOpenDialog
// has it expanded inline; its name is not recovered. The narrow dialog runs where the system has no
// wide one.
inline bool fn_0062fab0_WideFileOpenDlg(tString &fileName, tString &ext, tString &dirName)
{
    tString filter;

    if (ext.mStrLen())
    {
        filter = "*.";
        filter += ext;
        filter += (iBasicStringElement)0;
        filter += (iBasicStringElement)0;
    }

    WCHAR fileBuf[MAX_PATH];
    if (fileName.mStrLen())
    {
        tString full(fileName);
        if (ext.mStrLen())
        {
            full += ".";
            full += ext;
        }
        full.mCopyWideStr(fileBuf, MAX_PATH);
    }
    else
        fileBuf[0] = 0;

    WCHAR *initialDir = NULL;
    WCHAR dirBuf[MAX_PATH];
    if (dirName.mStrLen())
        initialDir = gCopyWideStr(dirName, dirBuf);

    OPENFILENAMEW ofn;
    WCHAR filterBuf[MAX_PATH];
    WCHAR extBuf[MAX_PATH];

    ofn.lStructSize = sizeof(OPENFILENAMEW);
    ofn.hwndOwner = NULL;
    ofn.hInstance = NULL;
    ofn.lpstrFilter = gCopyWideStr(filter, filterBuf);
    ofn.lpstrCustomFilter = NULL;
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFileTitle = NULL;
    ofn.lpstrInitialDir = initialDir;
    ofn.lpstrTitle = NULL;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    ofn.nFileOffset = 0;
    ofn.nFileExtension = 0;
    ofn.lpstrDefExt = gCopyWideStr(ext, extBuf);
    ofn.lCustData = 0;
    ofn.lpfnHook = NULL;

    if (!GetOpenFileNameW(&ofn))
    {
        if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
            return WinFileOpenDlg(fileName, ext, dirName);
        DWORD err = CommDlgExtendedError();
        if (err == 0)
            return false;
        if (err == CDERR_INITIALIZATION)
            return WinFileOpenDlg(fileName, ext, dirName);
        throw "Error in OS File Open";
    }
    fileName = fileBuf;
    return true;
}

// MATCH-ONLY: the path's assignment, a call in the original to the body all the cookies' assignments
// share (STARFLEETOP 0x00636080), which the compiler does past its eight levels of inline expansion.
// It goes by tPathIterator's name, which no other object defines: a call to tCookie's own would tell VC6 before twIORequestQueue::mAdd
// (STARFLEETOP 0x00634810) that it cannot throw, and tVolume's is known not to throw already, where
// the original stores the unwind state of the path returned. A throw that is never reached in
// tCookie's or tSession's assignment cures the first, but changes mGetAppPath (STARFLEETOP 0x0062e9f0).
inline void fn_0062fab0_assign8( tPathIterator &cookie, const tPathIterator &other )	{ cookie = other; }
inline void fn_0062fab0_assign7( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign8( cookie, other ); }
inline void fn_0062fab0_assign6( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign7( cookie, other ); }
inline void fn_0062fab0_assign5( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign6( cookie, other ); }
inline void fn_0062fab0_assign4( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign5( cookie, other ); }
inline void fn_0062fab0_assign3( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign4( cookie, other ); }
inline void fn_0062fab0_assign2( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign3( cookie, other ); }
inline void fn_0062fab0_assign( tPathIterator &cookie, const tPathIterator &other )	{ fn_0062fab0_assign2( cookie, other ); }

// The dialog starts in the directory's full name (twDir +0x8c).
// MATCH-ONLY: fn_0062e1c0_budget leaves no code; it takes a share of the inline budget, so that the
// cookie's copy (0x00407c5b) in the returned path stays a call, as in the original.
// FUNCTION: STARFLEETOP 0x0062fab0
tPath twFileSystemPart::mFileOpenDialog(tSession session, tString &prompt, tString &filter, tDir dir)
{
    tPath path;
    tString fileName(prompt);
    tString dirName;

    if (dir.mValid())
        dirName = BindPart(tFSCookiePart)->fFSCookies.fDirCookies.fn_0062e7c0_mResolve(dir).f_8c;
    if (fn_0062fab0_WideFileOpenDlg(fileName, filter, dirName))
        fn_0062fab0_assign((tPathIterator &)path, (const tPathIterator &)WinParsePath(session, fileName));
    WinResetCWD();
    fn_0062e1c0_budget((const int *)&path); fn_0062e1c0_budget((const int *)&path);
    fn_0062e1c0_budget((const int *)&path); fn_0062e1c0_budget((const int *)&path);
    return path;
}

// FUNCTION: STARFLEETOP 0x0062ff80
iWideChar *gCopyWideStr(tString &str, iWideChar *buffer)
{
    if (buffer)
    {
        str.mCopyWideStr(buffer, MAX_PATH);
        return buffer;
    }
    str.mCopyWideStr(g_00c3cbf0, MAX_PATH);
    return g_00c3cbf0;
}

// FUNCTION: STARFLEETOP 0x0062ffc0
unsigned char WinResetCWD(void)
{
    unsigned char result;
    tString path(GetCommandLineA());

    if (path[0] == '"')
    {
        tString quoted(path.mStrChr('"') + 1);
        quoted.mEndStrAt(quoted.mStrChr('"'));
        path = quoted;
    }
    else
    {
        if (path.mStrChr(' ') != path.end())
            path.mEndStrAt(path.mStrChr(' '));
        if (path.mStrChr('\t') != path.end())
            path.mEndStrAt(path.mStrChr('\t'));
        if (path.mStrChr('\n') != path.end())
            path.mEndStrAt(path.mStrChr('\n'));
    }

    tString dir(path);
    dir.mEndStrAt(dir.mStrRChr('\\'));
    path = dir;

    path.mCopyWideStr(g_00c3cbf0, MAX_PATH);
    if (SetCurrentDirectoryW(g_00c3cbf0))
        result = true;
    else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
    {
        path.mCopyCharStr(g_00c3caec, MAX_PATH);
        SetCurrentDirectoryA(g_00c3caec);
        result = true;
    }
    return result;
}

// The SDK names this WinFileOpenDlg. The original inlines gCopyCharStr (out of line at
// 0x00631930, later in this unit) at each buffer copy below; under /O2 alone it is written out.
// FUNCTION: STARFLEETOP 0x00630240
bool WinFileOpenDlg(tString &fileName, tString &ext, tString &dirName)
{
    tString filter;

    if (ext.mStrLen())
    {
        filter = "*.";
        filter += ext;
        filter += (iBasicStringElement)0;
        filter += (iBasicStringElement)0;
    }

    char fileBuf[MAX_PATH];
    if (fileName.mStrLen())
    {
        tString full(fileName);
        if (ext.mStrLen())
        {
            full += ".";
            full += ext;
        }
        full.mCopyCharStr(g_00c3caec, MAX_PATH);
        strcpy(fileBuf, g_00c3caec);
    }
    else
        fileBuf[0] = 0;

    char *initialDir = NULL;
    char dirBuf[MAX_PATH];
    if (dirName.mStrLen())
    {
        char *buffer = dirBuf;
        if (buffer)
        {
            dirName.mCopyCharStr(buffer, MAX_PATH);
            initialDir = buffer;
        }
        else
        {
            dirName.mCopyCharStr(g_00c3caec, MAX_PATH);
            initialDir = g_00c3caec;
        }
    }

    OPENFILENAMEA ofn;
    char filterBuf[MAX_PATH];
    char extBuf[MAX_PATH];
    char *buffer;
    char *str;

    ofn.lStructSize = sizeof(OPENFILENAMEA);
    ofn.hwndOwner = NULL;
    ofn.hInstance = NULL;
    buffer = filterBuf;
    if (buffer)
    {
        filter.mCopyCharStr(buffer, MAX_PATH);
        str = buffer;
    }
    else
    {
        filter.mCopyCharStr(g_00c3caec, MAX_PATH);
        str = g_00c3caec;
    }
    ofn.lpstrFilter = str;
    ofn.lpstrCustomFilter = NULL;
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFileTitle = NULL;
    ofn.lpstrInitialDir = initialDir;
    ofn.lpstrTitle = NULL;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    ofn.nFileOffset = 0;
    ofn.nFileExtension = 0;
    buffer = extBuf;
    if (buffer)
    {
        ext.mCopyCharStr(buffer, MAX_PATH);
        str = buffer;
    }
    else
    {
        ext.mCopyCharStr(g_00c3caec, MAX_PATH);
        str = g_00c3caec;
    }
    ofn.lpstrDefExt = str;
    ofn.lCustData = 0;
    ofn.lpfnHook = NULL;

    if (!GetOpenFileNameA(&ofn))
    {
        DWORD err = CommDlgExtendedError();
        if (err == 0)
            return false;
        throw "Error in OS File Open";
    }
    fileName = fileBuf;
    return true;
}

bool fn_00630a00(tString &fileName, tString &ext, tString &dirName);

// HYPOTHESIS: the wide counterpart of fn_00630a00 (STARFLEETOP 0x00630a00), as mFileSaveDialog has it
// expanded inline; its name is not recovered. The narrow dialog runs where the system has no wide one.
inline bool fn_00630530_WideFileSaveDlg(tString &fileName, tString &ext, tString &dirName)
{
    tString filter;

    if (ext.mStrLen())
    {
        filter = "*.";
        filter += ext;
        filter += (iBasicStringElement)0;
        filter += (iBasicStringElement)0;
    }

    WCHAR fileBuf[MAX_PATH];
    if (fileName.mStrLen())
    {
        tString full(fileName);
        if (ext.mStrLen())
        {
            full += ".";
            full += ext;
        }
        full.mCopyWideStr(fileBuf, MAX_PATH);
    }
    else
        fileBuf[0] = 0;

    WCHAR *initialDir = NULL;
    WCHAR dirBuf[MAX_PATH];
    if (dirName.mStrLen())
        initialDir = gCopyWideStr(dirName, dirBuf);

    OPENFILENAMEW ofn;
    WCHAR filterBuf[MAX_PATH];
    WCHAR extBuf[MAX_PATH];

    ofn.lStructSize = sizeof(OPENFILENAMEW);
    ofn.hwndOwner = NULL;
    ofn.hInstance = NULL;
    ofn.lpstrFilter = gCopyWideStr(filter, filterBuf);
    ofn.lpstrCustomFilter = NULL;
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFileTitle = NULL;
    ofn.lpstrInitialDir = initialDir;
    ofn.lpstrTitle = NULL;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY;
    ofn.nFileOffset = 0;
    ofn.nFileExtension = 0;
    ofn.lpstrDefExt = gCopyWideStr(ext, extBuf);
    ofn.lCustData = 0;
    ofn.lpfnHook = NULL;

    if (!GetSaveFileNameW(&ofn))
    {
        if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
            return fn_00630a00(fileName, ext, dirName);
        DWORD err = CommDlgExtendedError();
        if (err == 0)
            return false;
        if (err == CDERR_INITIALIZATION)
            return fn_00630a00(fileName, ext, dirName);
        throw "Error in OS File Open";
    }
    fileName = fileBuf;
    return true;
}

// MATCH-ONLY: the path's assignment again, as fn_0062fab0_assign has it, but by tDirIterator's name,
// which the original folds into the same body (STARFLEETOP 0x00636080). mFileOpenDialog has made VC6
// compile tPathIterator's by now, so a call to that one is known not to throw and stores no unwind states.
inline void fn_00630530_assign8( tDirIterator &cookie, const tDirIterator &other )	{ cookie = other; }
inline void fn_00630530_assign7( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign8( cookie, other ); }
inline void fn_00630530_assign6( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign7( cookie, other ); }
inline void fn_00630530_assign5( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign6( cookie, other ); }
inline void fn_00630530_assign4( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign5( cookie, other ); }
inline void fn_00630530_assign3( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign4( cookie, other ); }
inline void fn_00630530_assign2( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign3( cookie, other ); }
inline void fn_00630530_assign( tDirIterator &cookie, const tDirIterator &other )	{ fn_00630530_assign2( cookie, other ); }

// The same as mFileOpenDialog (STARFLEETOP 0x0062fab0), over the save dialog.
// MATCH-ONLY: fn_0062e1c0_budget, for the reason given there.
// FUNCTION: STARFLEETOP 0x00630530
tPath twFileSystemPart::mFileSaveDialog(tSession session, tString &prompt, tString &filter, tDir dir)
{
    tPath path;
    tString fileName(prompt);
    tString dirName;

    if (dir.mValid())
        dirName = BindPart(tFSCookiePart)->fFSCookies.fDirCookies.fn_0062e7c0_mResolve(dir).f_8c;
    if (fn_00630530_WideFileSaveDlg(fileName, filter, dirName))
        fn_00630530_assign((tDirIterator &)path, (const tDirIterator &)WinParsePath(session, fileName));
    WinResetCWD();
    fn_0062e1c0_budget((const int *)&path); fn_0062e1c0_budget((const int *)&path);
    fn_0062e1c0_budget((const int *)&path); fn_0062e1c0_budget((const int *)&path);
    return path;
}

// HYPOTHESIS: the save-dialog counterpart of WinFileOpenDlg; no name evidence yet.
// FUNCTION: STARFLEETOP 0x00630a00
bool fn_00630a00(tString &fileName, tString &ext, tString &dirName)
{
    tString filter;

    if (ext.mStrLen())
    {
        filter = "*.";
        filter += ext;
        filter += (iBasicStringElement)0;
        filter += (iBasicStringElement)0;
    }

    char fileBuf[MAX_PATH];
    if (fileName.mStrLen())
    {
        tString full(fileName);
        if (ext.mStrLen())
        {
            full += ".";
            full += ext;
        }
        full.mCopyCharStr(g_00c3caec, MAX_PATH);
        strcpy(fileBuf, g_00c3caec);
    }
    else
        fileBuf[0] = 0;

    char *initialDir = NULL;
    char dirBuf[MAX_PATH];
    if (dirName.mStrLen())
    {
        char *buffer = dirBuf;
        if (buffer)
        {
            dirName.mCopyCharStr(buffer, MAX_PATH);
            initialDir = buffer;
        }
        else
        {
            dirName.mCopyCharStr(g_00c3caec, MAX_PATH);
            initialDir = g_00c3caec;
        }
    }

    OPENFILENAMEA ofn;
    char filterBuf[MAX_PATH];
    char extBuf[MAX_PATH];
    char *buffer;
    char *str;

    ofn.lStructSize = sizeof(OPENFILENAMEA);
    ofn.hwndOwner = NULL;
    ofn.hInstance = NULL;
    buffer = filterBuf;
    if (buffer)
    {
        filter.mCopyCharStr(buffer, MAX_PATH);
        str = buffer;
    }
    else
    {
        filter.mCopyCharStr(g_00c3caec, MAX_PATH);
        str = g_00c3caec;
    }
    ofn.lpstrFilter = str;
    ofn.lpstrCustomFilter = NULL;
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFileTitle = NULL;
    ofn.lpstrInitialDir = initialDir;
    ofn.lpstrTitle = NULL;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY;
    ofn.nFileOffset = 0;
    ofn.nFileExtension = 0;
    buffer = extBuf;
    if (buffer)
    {
        ext.mCopyCharStr(buffer, MAX_PATH);
        str = buffer;
    }
    else
    {
        ext.mCopyCharStr(g_00c3caec, MAX_PATH);
        str = g_00c3caec;
    }
    ofn.lpstrDefExt = str;
    ofn.lCustData = 0;
    ofn.lpfnHook = NULL;

    if (!GetSaveFileNameA(&ofn))
    {
        DWORD err = CommDlgExtendedError();
        if (err == 0)
            return false;
        throw "Error in OS File Open";
    }
    fileName = fileBuf;
    return true;
}

// FUNCTION: STARFLEETOP 0x00630cf0
tPath twFileSystemPart::mPathFromWinString(tSession session, tString name)
{
    return WinParsePath(session, name);
}

// The path's full name (twPath +0x7c), as in mDuplicatePath.
// FUNCTION: STARFLEETOP 0x00630d70
tString twFileSystemPart::mWinStringFromPath(tPath path)
{
    twPath &source = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.fn_0061c070_mResolve(path);
    return source.f_7c;
}

// FUNCTION: STARFLEETOP 0x00630eb0
tDir twFileSystemPart::mGetSpecialDir(tSession session, eSpecialDir which)
{
    tString path;
    char name[MAX_PATH];
    WCHAR wideName[MAX_PATH];

    switch (which)
    {
    case 4:
        if (GetWindowsDirectoryW(wideName, MAX_PATH))
            path = wideName;
        else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
        {
            if (GetWindowsDirectoryA(name, MAX_PATH))
                path = name;
        }
        break;
    case 5:
        if (GetSystemDirectoryW(wideName, MAX_PATH))
            path = wideName;
        else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
        {
            if (GetSystemDirectoryA(name, MAX_PATH))
                path = name;
        }
        break;
    case 6:
        if (GetCurrentDirectoryW(MAX_PATH, wideName))
            path = wideName;
        else if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED)
        {
            if (GetCurrentDirectoryA(MAX_PATH, name))
                path = name;
        }
        break;
    default:
        throw "Someone asked for an invalid special directory!";
    }

    if (path[path.mStrLen() - 1] != '\\')
        path += "\\";
    tDir dir;
    dir = WinParseDir(session, path);
    return dir;
}

// MATCH-ONLY: the original's instance of tVolIterator's copy constructor (0x006345b0) is the
// compiler's copy of the inline function in Tiger/tgfsys.h; with inline expansion off, a copy makes
// this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tVolIterator_copy( tVolIterator &iterator )
{ tVolIterator copy( iterator ); }
// MATCH-ONLY: twIORequestQueueManager::mRequest (0x00634b50) stores no unwind state before it calls
// tCookie's constructor, as the compiler had already compiled that inline function and knew that it
// cannot throw. The earlier caller in the original's file is not recovered; this one stands for it.
void fn_emit_tCookie_twfsys()
{ tCookie cookie; }
#pragma inline_depth()

#include "Tiger/tcglue.h"
#include "unsorted/twIORequest.h"

// Named by the exe's symbol; defined in tgfsys.cpp.
unsigned long AsynchIOMain(void *data);
void *OpenForWrite(tString &path);
void *OpenForRead(tString &path);

// The write calls mResolve out of line; the read has it expanded.
// FUNCTION: STARFLEETOP 0x006340b0
void twIORequest::mProcessRequest( void )
{
    BOOL done;
    DWORD transferred;
    try
    {
        switch (f_00)
        {
        case fn_twIORequestType_0:
        {
            twPath &path = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.fn_006340b0_mResolve(f_04);
            if (path.f_a8 < 2)
            {
                path.mEnsureFileClosed();
                path.f_a4 = OpenForRead(path.f_7c);
                path.f_a8 = 2;
                if (path.f_a4 == INVALID_HANDLE_VALUE)
                    path.f_a8 = 0;
            }
            HANDLE file = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.fn_006340b0_mResolve(f_04).f_a4;
            SetFilePointer(file, f_18, NULL, FILE_BEGIN);
            done = ReadFile(file, f_14, f_1c, &transferred, NULL);
            break;
        }
        case fn_twIORequestType_1:
        {
            twPath *path = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.mResolve(f_04);
            if (path->f_a8 < 3)
            {
                path->mEnsureFileClosed();
                path->f_a4 = OpenForWrite(path->f_7c);
                path->f_a8 = 3;
                if (path->f_a4 == INVALID_HANDLE_VALUE)
                    path->f_a8 = 0;
            }
            HANDLE file = BindPart(tFSCookiePart)->fFSCookies.fPathCookies.mResolve(f_04)->f_a4;
            SetFilePointer(file, f_18, NULL, FILE_BEGIN);
            done = WriteFile(file, f_14, f_1c, &transferred, NULL);
            break;
        }
        }
        if (!done)
            throw "Error writing to file.";
        if (transferred != f_1c)
            throw "Incorrect number of bytes written to file.";
        if (f_20)
            f_20->fn_006340b0_vfunction0(f_04, 0, transferred);
    }
    catch (...)
    {
        if (f_20)
            f_20->fn_006340b0_vfunction0(f_04, transferred != f_1c, transferred);
    }
}

// The original inlines gCopyCharStr (out of line at 0x00631930) at both name copies below; under
// /O2 alone it is written out.
// FUNCTION: STARFLEETOP 0x006345f0
twIORequestQueue::twIORequestQueue(twQueueName name)
{
    char mutexName[MAX_PATH];
    char *buffer = mutexName;
    if (buffer)
        name.f_00.mCopyCharStr(buffer, MAX_PATH);
    else
        name.f_00.mCopyCharStr(g_00c3caec, MAX_PATH);
    clib::strcpy(mutexName + name.f_00.mStrLen(), "Mtx");
    f_18 = CreateMutexA(NULL, FALSE, mutexName);
    if (!f_18)
        throw "Error creating mutex";
    WaitForSingleObject(f_18, INFINITE);
    f_14 = 0;
    ReleaseMutex(f_18);

    name.f_00.mCopyCharStr(g_00c3caec, MAX_PATH);
    f_04 =CreateSemaphoreA(NULL, 1, 2, g_00c3caec);
    if (!f_04)
        throw "Error creating semaphore";

    OutputDebugStringA("Asynch Thread Local Startup.\n");
    DWORD threadId;
    f_00 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)AsynchIOMain, this, 0, &threadId);
    if (!f_00)
        throw "Error creating thread";
}

// The original inlines tQueue's destructor here (it stores tQueue<twIORequest>'s vtable and deletes
// the remaining nodes); unsorted/tQueue.h defines it.

// MATCH-ONLY: declared as specializations, so that VC6 calls the map's members that
// unsorted/fn_00636000.cpp defines and emits no copy of them.
typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _F, iterator _L );	// 0x006361a0
template<> fn_00684120_tree::_Pairib fn_00684120_tree::insert( const value_type& _V );	// 0x00636c40
namespace std
{
template<> void _Distance( fn_00684120_tree::const_iterator _F, fn_00684120_tree::const_iterator _L, unsigned int &_N, bidirectional_iterator_tag );	// 0x006377b0
template<> void _Construct( fn_00684120_tree::value_type *_P, const fn_00684120_tree::value_type &_V );	// 0x00637750
}

// The exe rethrows (_CxxThrowException with no object) when the semaphore calls fail.
// FUNCTION: STARFLEETOP 0x00634770
twIORequestQueue::~twIORequestQueue()
{
    if (!ReleaseSemaphore(f_04, 1, NULL))
        throw;
    if (!CloseHandle(f_04))
        throw;
    CloseHandle(f_00);
}

// HYPOTHESIS: the request's destructor is inline and empty, as mAdd leaves no call to it; it is
// claimed in tgfsys.cpp, which defines it the same way.
inline twIORequest::~twIORequest()
{
}

// HYPOTHESIS: the original inlines tQueue::push here; the header leaves it out of line for
// tSession::mAddCookie.
template <class tType>
inline void tQueue<tType>::push(tType &item)
{
    fn_QueueNode *node = new fn_QueueNode(item);
    if (f_04)
    {
        f_08->fNext = node;
        f_08 = node;
    }
    else
    {
        f_08 = node;
        f_04 = node;
    }
}

// FUNCTION: STARFLEETOP 0x00634810
void twIORequestQueue::mAdd(twIORequest request)
{
    WaitForSingleObject(f_18, INFINITE);
    if (f_14 == 0)
    {
        f_14 = 1;
        if (!ReleaseSemaphore(f_04, 1, NULL))
            throw;
    }
    fn_00634810_push(request);
    ReleaseMutex(f_18);
}

// The exe's map is not the toolchain's <map>: it keeps a nil node per map (0x14 bytes, freed by
// the inlined map destructor without a lock) and calls equal_range out of line.
// HYPOTHESIS: the queue's stop sequence below may be an inline member of twIORequestQueue; the
// exe gives it no name.
// FUNCTION: STARFLEETOP 0x00634940
twIORequestQueueManager::~twIORequestQueueManager()
{
    while (f_00.f_04)
    {
        twQueueName name(f_00.f_04->fItem->f_00);
        twIORequestQueue *queue = f_0c[name];
        WaitForSingleObject(queue->f_18, INFINITE);
        queue->f_14 = -1;
        ReleaseMutex(queue->f_18);
        if (!ReleaseSemaphore(queue->f_04, 1, NULL))
            throw;
        WaitForSingleObject(queue->f_04, INFINITE);
        f_0c.erase(name);
        f_00.pop();
    }
}

// The exe's unwind table puts the try after the name (state 5) and its catch-all funclet tells the
// request's callback of the failure with the size -1.
// HYPOTHESIS: the queue is built from the name's string, as the exe constructs the argument inline
// from it (tString constructor and assignment) rather than calling the name's copy constructor.
// FUNCTION: STARFLEETOP 0x00634b50
void twIORequestQueueManager::mRequest(twIORequest request)
{
    tString volName;
    volName = request.f_04.mGetParentDir().mGetParentVol().mGetSortName();
    twQueueName name(volName);
    try
    {
        if (f_0c.count(name) == 0)
        {
            f_0c[name] = new twIORequestQueue(name.f_00);
            f_00.push(name);
        }
        f_0c[name]->mAdd(request);
    }
    catch (...)
    {
        if (request.f_20)
            request.f_20->fn_006340b0_vfunction0(request.f_04, 1, -1);
    }
}

// MATCH-ONLY: the original's instances of tDir's and tVolume's copy constructors (0x00633e80,
// 0x00633e40) are the compiler's copies of the inline functions in Tiger/tgfsys.h; with inline
// expansion off, copies make this unit emit them. Not functions of the original.
#pragma inline_depth( 0 )
void fn_emit_tDir_copy( tDir &dir )
{
	tDir copy( dir );
}
void fn_emit_tVolume_copy( tVolume &volume )
{
	tVolume copy( volume );
}
#pragma inline_depth()

// MATCH-ONLY: the name's copy constructor (0x00635310) again, after the functions that call the game's copy:
// the map's operator[], which VC6 compiles last, expands it, as the claimed copy in unsorted/fn_00635360.cpp does.
inline twQueueName::twQueueName( const twQueueName &other ) { f_00 = other.f_00; }
