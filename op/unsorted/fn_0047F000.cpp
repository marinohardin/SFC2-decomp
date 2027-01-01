
#include <string>
#include "Common/Object.h"
#include "unsorted/tState_Skirmish.h"
#include "Source/states/tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
// The specialization of 0x00405f77, in unsorted/fn_00405000.cpp.
template<> std::string& std::string::assign(size_type _M, char _C);

// HYPOTHESIS: free function (hidden return slot, one stack argument); the owner class is unknown.
// FUNCTION: STARFLEETOP 0x0047f05d
std::string __stdcall fn_0047f05d(int index)
{
    std::string s;
    switch (index) {
    case 0:
        s.assign(1, 'F');
        break;
    case 1:
        s.assign(1, 'K');
        break;
    case 2:
        s.assign(1, 'R');
        break;
    case 3:
        s.assign(1, 'L');
        break;
    case 4:
        s.assign(1, 'H');
        break;
    case 5:
        s.assign(1, 'G');
        break;
    case 6:
        s.assign(1, 'I');
        break;
    case 7:
        s.assign(1, 'Z');
        break;
    case 16:
        s.assign(1, 'O');
        break;
    case 8:
        s.assign(1, 'P');
        break;
    case 9:
        s.assign(1, 'P');
        break;
    case 10:
        s.assign(1, 'P');
        break;
    case 11:
        s.assign(1, 'P');
        break;
    case 12:
        s.assign(1, 'P');
        break;
    case 13:
        s.assign(1, 'P');
        break;
    case 14:
        s.assign(1, 'P');
        break;
    case 15:
        s.assign(1, 'P');
        break;
    default:
        s.assign(1, ' ');
        break;
    }
    return s + "_Loading";
}

class c_005cf073_Object;
c_005cf073_Object *fn_004bdc4d();
const std::string &fn_004bdcb7();
const std::string &fn_004bdcbd();
const std::string &fn_004bdcc3();
const std::string &fn_004bdcc9();

#include "unsorted/c_0047f439_Owner.h"













#include "Common/Thread/ThreadPool.h"
#include "unsorted/tObject_0090b730.h"

// The object at 0x0090e008; empty lines keep the line numbers.
#include "unsorted/fn_0090e008_class.h"








#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00576da6_owner.h"
#include "unsorted/fn_00898c24_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMyApp.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tServerManager.h"

tSettings *fn_005d481f();

// HYPOTHESIS: the cursor of each race, "starrow" first.
extern const char *g_0084a458[];

// The game's application object, a tMyApp; unsorted/fn_0040C26C.cpp declares it with this class.
class fn_0040c28c_object;
extern fn_0040c28c_object g_00898c28;

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), which Optex.h does not declare:
// 0x0047f141 stores no exception state before the call that destroys the access pointer's tOptex.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/tCharacterCtlrS.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e *>(this)->Done();
}

// Loads the chosen campaign and starts the server for it.
// FUNCTION: STARFLEETOP 0x0047f141
void tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::fn_0047f141()
{
    m_0xa5 = true;
    if (!m_0xa7)
    {
        gObject_0090b730.fn_0060ca42(4);
        fn_005d481f()->SelectProfile(std::string("SinglePlayer"));

        tSFCFileDatabaseMgr *databaseMgr = fn_00576475();
        if (databaseMgr->Load(m_0x3c))
        {
            // The cast names 0x00576da6 by its claim, which is written on a view of the manager.
            tCampaignInfo &campaign = *(tCampaignInfo *)((fn_00576da6_owner *)databaseMgr)->fn_00576da6();
            tString name(campaign.m_e4);
            gObject_0092deb4->vfunction4(name);
            gObject_0092deb4->vfunction38(campaign.m_f4);
            gObject_0092deb4->vfunction26(campaign.m_bc);
            g_00898c24->vfunction9(g_0084a458[campaign.m_f4]);
            m_0xa6 = true;
            m_0x0d = true;

            // MATCH-ONLY: 0x0047f05d ignores the object the original loads into ecx for it, and is
            // claimed as a plain function.
            union { std::string (__stdcall *plain)(int); std::string (tState_SingleCampaignSelector::*member)(int); } loading;
            loading.plain = ::fn_0047f05d;
            m_0x10 = (this->*loading.member)(gObject_0092deb4->vfunction39());
            fn_004d31ed(m_0x10.c_str(), 1, 0, 640, 480);
            ((tMyApp *)&g_00898c28)->vfunction24();

            (*gObject_0092deb4->fn_004d16b2()).FUN_0042a535(name.mCharStr());
            (*gObject_0092deb4->fn_004d16b2()).FUN_0042a5ad(name.mCharStr());

            if (g_0090e008 == 0)
            {
                g_0090e008 = (fn_0090e008_class *)new tServerManager(0);
                ((tServerManager *)g_0090e008)->fn_005d428b();
                ((tServerManager *)g_0090e008)->fn_005d4523(0);
                ((tServerManager *)g_0090e008)->fn_005d449a();
            }
            m_0xad = true;
        }
    }
}

// HYPOTHESIS: a member of the single campaign selector (it calls 0x0047ebca on its own object).
// FUNCTION: STARFLEETOP 0x0047f41e
void tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::fn_0047f41e()
{
    fn_00576475()->Delete(m_0x3c);
    fn_0047ebca();
}

// MATCH-ONLY: the four getters ignore the object the original loads into ecx for them, and are
// claimed as plain functions.
typedef const std::string &(__fastcall *fn_004bdcb7_call)(c_005cf073_Object *object);

// FUNCTION: STARFLEETOP 0x0047f439
void c_0047f439_Owner::fn_0047f439(int code)
{
    std::string s;
    fn_0047f4ff();
    switch (code) {
    case 5: {
        const char *p = s.c_str();
        fn_0047f62e(p, ((fn_004bdcb7_call)fn_004bdcbd)(fn_004bdc4d()));
        break;
    }
    case 6: {
        const char *p = s.c_str();
        fn_0047f62e(p, ((fn_004bdcb7_call)fn_004bdcc3)(fn_004bdc4d()));
        break;
    }
    case 9: {
        const char *p = s.c_str();
        fn_0047f62e(p, ((fn_004bdcb7_call)fn_004bdcc9)(fn_004bdc4d()));
        break;
    }
    default: {
        const char *p = s.c_str();
        fn_0047f62e(p, ((fn_004bdcb7_call)fn_004bdcb7)(fn_004bdc4d()));
        break;
    }
    }
}

// FUNCTION: STARFLEETOP 0x0047f4ff
void c_0047f439_Owner::fn_0047f4ff()
{
    m_ac = 0;
    if (g_0090e008 != 0)
    {
        m_ae = 1;
        tThreadPool::Instance()->EmptyWorkQue(true);
        g_0090e008->fn_005d46d3();
    }
    gObject_0090b730.fn_0060ca42(0);
}

#include "unsorted/fn_00402fe2_sstream.h"

extern const char g_00843190[];
extern const char g_00844538[];
extern const char g_008443b0[];

// FUNCTION: STARFLEETOP 0x0047f53c
void c_0047f439_Owner::fn_0047f53c(const char *text, int seconds)
{
    std::stringstream stream;
    int minutes = seconds / 60;
    seconds = seconds % 60;
    stream << text << g_00843190 << minutes << g_00844538
           << (seconds < 10 ? "0" : "") << seconds;
    m_40.fn_004d288f(g_008443b0)->fn_004d2573(stream.str());
}

void fn_004d32c4(const char *name);
extern const char *g_0084a4c4;

// FUNCTION: STARFLEETOP 0x0047f621
void fn_0047f621()
{
    fn_004d32c4(g_0084a4c4);
}

extern const char *g_0084a4c8;

// FUNCTION: STARFLEETOP 0x0047f62e
void c_0047f439_Owner::fn_0047f62e(const char *text, const std::string &name)
{
    m_a4 = 1;
    m_20 = name;
    if (m_20.length() == 0)
    {
        fn_004d31ed(g_0084a4c8, 0, 0, 640, 480);
        m_40.fn_004d288f("ErrorMessage")->fn_004d2521(text);
    }
    else
    {
        fn_004d31ed(m_20.c_str(), 0, 0, 640, 480);
    }
}

#include <string.h>

#include "unsorted/c_0047f6b1_Owner.h"



// FUNCTION: STARFLEETOP 0x0047f6b1
void c_0047f6b1_Owner::fn_0047f6b1()
{
    m_a4 = 0;
    if (m_20.empty())
        fn_004d32c4(g_0084a4c8);
    else
        fn_004d32c4(m_20.c_str());
    m_20 = "";
}

// HYPOTHESIS: returns the address of a global object at 0x00914190 (type unknown).
extern char g_00914190[];

namespace tState_Namespace_SingleCampaignSelector
{

// HYPOTHESIS: the state object at 0x00914190; its name is not known.
// FUNCTION: STARFLEETOP 0x0047f716
// FUNCTION: STARFLEETOP 0x0047f70a
// FUNCTION: STARFLEETOP 0x0047f700
tState_SingleCampaignSelector g_00914190;

}

// FUNCTION: STARFLEETOP 0x0047f720
char *fn_0047f720()
{
    return g_00914190;
}

void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047f764
void fn_0047f764()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0047f770
void fn_0047f770()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0047f77c
void fn_0047f77c()
{
    atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x00915548, built as the identity; its name is not known.
// FUNCTION: STARFLEETOP 0x0047f78d
tMatrix g_00915548;

// HYPOTHESIS: the pointer kept at 0x00915540 to the static skirmish state (type unknown here).
extern void *g_00915540;

// FUNCTION: STARFLEETOP 0x0047f79f
void *fn_0047f79f()
{
    return g_00915540;
}

// FUNCTION: STARFLEETOP 0x0047f7a5
char *tState_Skirmish::vfunction13()
{
    return "skirmish";
}

// FUNCTION: STARFLEETOP 0x0047f7ab
tState_Skirmish::tState_Skirmish()
{
    // HYPOTHESIS: the vectors at 0x1124, 0x1138 and 0x119c are built by their inlined constructors.



    field_0x1154 = 0;
    field_0x129c = 0;
    field_0x1120 = 0;
    field_0x1121 = 0;
    g_00915540 = this;
}

// FUNCTION: STARFLEETOP 0x0047f95d
// FUNCTION: STARFLEETOP 0x0047f979
tState_Skirmish::~tState_Skirmish()
{
    // HYPOTHESIS: the object at 0x1154 is deleted through its virtual destructor; its class is unknown.
    delete (tObject *)field_0x1154;
}

long fn_004d33a8(long arg1, long arg2);
