#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientMapPanelCreator.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/tMetaClientNewsPanelCreator.h"
#include "unsorted/tMetaClientSupplyDockPanelCreator.h"
#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/tMedalsPanelCreator.h"
#include "unsorted/tPlayerRelayCCreator.h"
#include "unsorted/tMessengerRelayCreator.h"
#include "unsorted/tPlayerInfoPanelCreator.h"
#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/tMetaClientPlayerListPanelCreator.h"
#include "unsorted/tMetaClientHelpListPanelCreator.h"
#include "unsorted/tObject_0092deb4.h"
#include <string>
#include <vector>
#include "Tiger/tstring.h"
// tPanelMgr and the members it holds are in unsorted/tPanelMgr.h; empty lines keep the line numbers.
#include "unsorted/tPanelMgr.h"









































































































































































































































// FUNCTION: STARFLEETOP 0x00607faa
// FUNCTION: STARFLEETOP 0x00607fd5
tPanelMgr::~tPanelMgr()
{
    delete m_0x22c;
    m_0x22c = 0;
    fn_006082e2();
}

// HYPOTHESIS: an 8-byte table entry (two 32-bit fields of unknown meaning). Six other
// modules each report the byte size of their table and hand out its first entry; this
// function joins them into one table after four fixed entries, ending with a fifth fixed one.
struct fn_0060810e_entry {
    int a;
    int b;
};

int fn_005fecbf();
fn_0060810e_entry *fn_005feca4();
int fn_005fc79c();
fn_0060810e_entry *fn_005fc781();
int fn_005f5316();
fn_0060810e_entry *fn_005f52fb();
int fn_005f220a();
fn_0060810e_entry *fn_005f21ef();
int fn_00602764();
fn_0060810e_entry *fn_00602749();
int fn_006054e8();
fn_0060810e_entry *fn_006054cd();
extern fn_0060810e_entry g_0087b7d0[5];
extern fn_0060810e_entry *g_00c3a68c;
// FUNCTION: STARFLEETOP 0x0060810e
void fn_0060810e()
{
    int n1 = fn_005fecbf() / 8;
    int n2 = fn_005fc79c() / 8;
    int n3 = fn_005f5316() / 8;
    int n4 = fn_005f220a() / 8;
    int n5 = fn_00602764() / 8;
    int n6 = fn_006054e8() / 8;
    int i;
    int n;
    g_00c3a68c = new fn_0060810e_entry[n1 + n2 + n3 + n4 + n5 + n6 + 5];
    n = 0;
    for (i = 0; i < 4; i++)
        g_00c3a68c[n++] = g_0087b7d0[i];
    for (i = 0; i < n1; i++, n++)
        g_00c3a68c[n] = fn_005feca4()[i];
    for (i = 0; i < n2; i++, n++)
        g_00c3a68c[n] = fn_005fc781()[i];
    for (i = 0; i < n3; i++, n++)
        g_00c3a68c[n] = fn_005f52fb()[i];
    for (i = 0; i < n4; i++, n++)
        g_00c3a68c[n] = fn_005f21ef()[i];
    for (i = 0; i < n5; i++, n++)
        g_00c3a68c[n] = fn_00602749()[i];
    for (i = 0; i < n6; i++, n++)
        g_00c3a68c[n] = fn_006054cd()[i];
    g_00c3a68c[n] = g_0087b7d0[4];
}

// HYPOTHESIS: releases the table fn_0060810e builds.
// FUNCTION: STARFLEETOP 0x006082e2
void tPanelMgr::fn_006082e2()
{
    delete[] g_00c3a68c;
}

// HYPOTHESIS: this is the whole function that starts at 0x006082ef; the analysis records its
// exception-handling prolog (10 bytes) and its body (0x006082f9, 410 bytes) as two functions, so
// the body is scored against a build that also carries the prolog. Unless the member at +0x200
// is set, it makes one creator of each of six kinds and stores what each creator's inherited
// function (0x00607460) returns in the container at +0x1f0, under the keys 0 to 5.
// FUNCTION: STARFLEETOP 0x006082ef
void tPanelMgr::fn_006082f9()
{
    if (!fn_inline_0x200()) {
        tMetaClientMapPanelCreator mapCreator;
        m_0x1f0.fn_0060a8f0(0) = mapCreator.vfunction2();
        tMetaClientMissionPanelCreator missionCreator;
        m_0x1f0.fn_0060a8f0(1) = missionCreator.vfunction2();
        tMetaClientNewsPanelCreator newsCreator;
        m_0x1f0.fn_0060a8f0(2) = newsCreator.vfunction2();
        tMetaClientSupplyDockPanelCreator supplyDockCreator;
        m_0x1f0.fn_0060a8f0(3) = supplyDockCreator.vfunction2();
        tMetaClientShipPanelCreator shipCreator;
        m_0x1f0.fn_0060a8f0(4) = shipCreator.vfunction2();
        tMedalsPanelCreator medalsCreator;
        m_0x1f0.fn_0060a8f0(5) = medalsCreator.vfunction2();
    }
}

// HYPOTHESIS: the object each value in the container at +0x1f0 points to; only its virtual slot
// 10 (taking one int, called with 1) is known.
class fn_00608493_panel {
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11(int flag);
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
};

// HYPOTHESIS: for every value in the container at +0x1f0, call that object's virtual slot 10
// with 1, then empty the container (0x0060ab15).
// FUNCTION: STARFLEETOP 0x00608493
void tPanelMgr::fn_00608493()
{
    for (fn_0060a8f0_container::iterator it = m_0x1f0.begin(); it != m_0x1f0.end(); ++it) {
        fn_00608493_panel *panel = (fn_00608493_panel *)(*it).second;
        if (panel)
            panel->vfunction11(1);
    }
    m_0x1f0.fn_0060ab15();
}

// HYPOTHESIS: this is the body of the function that starts at 0x006084da (see above). If the
// container at +0x1d0 is empty, it makes a player relay creator and a messenger relay creator and
// appends what each one's inherited function (0x00607460) returns.
// FUNCTION: STARFLEETOP 0x006084da
void tPanelMgr::fn_006084e4()
{
    if (m_0x1d0.size() == 0) {
        tPlayerRelayCCreator playerCreator;
        m_0x1d0.fn_00571a69(playerCreator.vfunction2());
        tMessengerRelayCreator messengerCreator;
        m_0x1d0.fn_00571a69(messengerCreator.vfunction2());
    }
}

// HYPOTHESIS: for every value in the vector at +0x1d0, call that object's virtual slot 10 with 1
// (as fn_00608493 does for the container at +0x1f0), then erase the whole range (0x00425ed6).
// FUNCTION: STARFLEETOP 0x0060857a
void tPanelMgr::fn_0060857a()
{
    for (void **it = m_0x1d0.begin(); it != m_0x1d0.end(); ++it) {
        fn_00608493_panel *panel = (fn_00608493_panel *)*it;
        if (panel)
            panel->vfunction11(1);
    }
    m_0x1d0.clear();
}

// HYPOTHESIS: this is the body of the function that starts at 0x006085b5 (see above). If the
// vector at +0x1e0 is empty, it makes a player info creator and a chat panel creator and appends
// what each one's inherited function (0x00607460) returns; when the member at +0x1cc is 5 it
// stores a player list panel under key 0 of the container at +0x204, and it always stores a help
// list panel under key 1.
// FUNCTION: STARFLEETOP 0x006085b5
void tPanelMgr::fn_006085bf()
{
    if (m_0x1e0.size() == 0) {
        tPlayerInfoPanelCreator playerInfoCreator;
        m_0x1e0.fn_00571a69(playerInfoCreator.vfunction2());
        tMetaClientChatPanelCreator chatCreator;
        m_0x1e0.fn_00571a69(chatCreator.vfunction2());
        if (m_0x1cc == 5) {
            tMetaClientPlayerListPanelCreator playerListCreator;
            m_0x204.fn_0060a951(0) = playerListCreator.vfunction2();
        }
        tMetaClientHelpListPanelCreator helpListCreator;
        m_0x204.fn_0060a951(1) = helpListCreator.vfunction2();
    }
}

// HYPOTHESIS: the counterpart of fn_006085bf: for every value in the vector at +0x1e0 and in the
// container at +0x204, call that object's virtual slot 10 with 1, then empty both.
// FUNCTION: STARFLEETOP 0x006086e9
void tPanelMgr::fn_006086e9()
{
    for (void **it = m_0x1e0.begin(); it != m_0x1e0.end(); ++it) {
        fn_00608493_panel *panel = (fn_00608493_panel *)*it;
        if (panel)
            panel->vfunction11(1);
    }
    m_0x1e0.clear();
    for (fn_0060a951_container::iterator it2 = m_0x204.begin(); it2 != m_0x204.end(); ++it2) {
        fn_00608493_panel *panel = (fn_00608493_panel *)(*it2).second;
        if (panel)
            panel->vfunction11(1);
    }
    m_0x204.fn_0060ac16();
}

#include "unsorted/tObject_0090b730.h"
// HYPOTHESIS: calls slots 86 and 109 of the object at 0x0092deb4, then slot 15 for every index
// below its slot 9 count, from the last down to the first, then the function of the global object
// at 0x0090b730. It does not use this.
// FUNCTION: STARFLEETOP 0x00608766
void tPanelMgr::fn_00608766()
{
    gObject_0092deb4->vfunction86();
    gObject_0092deb4->vfunction109();
    int count = gObject_0092deb4->vfunction9();
    while (count > 0) {
        gObject_0092deb4->vfunction15(--count);
    }
    gObject_0090b730.fn_0060cac6();
}

// HYPOTHESIS: the object each value in the vector at +0x1e0 points to; only its non-virtual
// function 0x00607676 (taking no argument) is known.
class fn_00607676_panel {
public:
    void fn_00607676();
};

// HYPOTHESIS: two globals passed by value to two free functions; their types are not known.
extern void *g_0087b69c;
extern void *g_0087b684;
void fn_004d3306(void *arg);
void fn_004d32c4(void *arg);
void fn_004d3e88();

// HYPOTHESIS: clears the flag at +0xfc, calls three members of this, then 0x00607676 on every
// object in the vector at +0x1e0; when the member at +0x1cc is 4 it passes the global at
// 0x0087b69c to 0x004d3306; then calls the member at +0x100, another member of this, passes the
// global at 0x0087b684 to 0x004d32c4, calls 0x004d3e88 and returns true.
// FUNCTION: STARFLEETOP 0x00608b4e
bool tPanelMgr::vfunction4()
{
    m_0x0fc = false;
    fn_0060a6fd();
    fn_0060a796();
    fn_006094a3();
    for (void **it = m_0x1e0.begin(); it != m_0x1e0.end(); ++it)
        ((fn_00607676_panel *)*it)->fn_00607676();
    if (m_0x1cc == 4)
        fn_004d3306(g_0087b69c);
    m_0x100.fn_004d290d();
    fn_0060918d();
    fn_004d32c4(g_0087b684);
    fn_004d3e88();
    return true;
}

// HYPOTHESIS: free functions and globals fn_00608bd1 uses; their types are not known beyond how
// they are called. The data at 0x0087bac8 is read as a C string, and 0x008443c0 and 0x0087baa0
// are passed by address.
bool fn_0046aa10(fn_0046aa10_message *msg);
void fn_004d31ed(void *arg, int a, int b, int width, int height);
extern void *g_0087b6a0;
extern void *g_0087b688;
extern void *g_0087b68c;
extern void *g_0087b6bc;
extern const char g_0087bac8[];
extern const char g_008443c0[];
extern const char g_0087baa0[];
class fn_005ef71a_object {
public:
    void fn_005ef71a();
};
fn_005ef71a_object *fn_005edc3b();
class fn_00600bd5_object {
public:
    void fn_00600bd5();
};
fn_00600bd5_object *fn_00600ab8();
class fn_0060a617_object {
public:
    int fn_0060a617();
};
fn_0060a617_object *fn_00607d61();
// HYPOTHESIS: the global objects at 0x0091f930 and 0x0091a298 share a test (0x004bda12).
class fn_004bda12_object {
public:
    bool fn_004bda12();
};
extern fn_004bda12_object g_0091f930;
extern fn_004bda12_object g_0091a298;
void fn_004be3e3();
void fn_004be0d0();
void fn_004bd534();

// HYPOTHESIS: the analysis records this function's body (1190 bytes) as 0x00608bd1, apart from its
// exception-handling prolog at 0x00608bc7. Built whole, it starts with that prolog, so the body
// cannot be scored at 0x00608bd1: every instruction sits 10 bytes off. Both addresses are listed in
// analysis/results/boundary_errors.tsv; this whole function is decoded from the body and carries no annotation until the
// analysis records 0x00608bc7 and 0x00608bd1 as one function.
// It pumps messages through fn_0046aa10: while the flag at +0x170 is set it only waits for
// message 0x10032 (or, the first time, opens a box); otherwise it dispatches each message by id,
// then updates the current panels of the containers at +0x1f0, +0x1e0 and +0x204 through their
// virtual slot 15.
void tPanelMgr::vfunction3()
{
    fn_0046aa10_message msg;

    if (m_0x224 && vfunction21())
        return;

    if (m_0x170) {
        if (m_0x164) {
            while (fn_0046aa10(&msg)) {
                if (msg.id == 0x10032) {
                    m_0x164 = false;
                    fn_004d32c4(g_0087b6a0);
                    vfunction20();
                }
            }
        } else {
            m_0x164 = true;
            fn_004d31ed(g_0087b6a0, 0, 0, 0x280, 0x1e0);
            std::string text(g_0087bac8);
            m_0x100.fn_004d288f(g_008443c0)->fn_004d2573(text);
        }
        return;
    }

    fn_005edc3b()->fn_005ef71a();
    while (fn_0046aa10(&msg)) {
        if ((msg.id == 2 || msg.id == 0x100) && m_0x280.size() != 0) {
            m_0x280.clear();
            continue;
        }
        if (m_0x225) {
            switch (msg.id) {
            case 0x10003:
                fn_004d32c4(g_0087b688);
                vfunction20();
                return;
            case 0x10004:
                m_0x225 = false;
                fn_004d32c4(g_0087b688);
                fn_00609e57(m_0x21c);
                break;
            }
            continue;
        }
        switch (msg.id) {
        case 0x10006:
            fn_006099f1();
            break;
        case 0x10005:
            fn_006094c7();
            break;
        case 0x10001:
            fn_00600ab8()->fn_00600bd5();
            m_0x21c = fn_00607d61()->fn_0060a617();
            fn_00609e57(5);
            fn_0060a690();
            fn_004d31ed(g_0087b688, 0, 0, 0x280, 0x1e0);
            m_0x225 = true;
            break;
        case 0x10000:
            fn_0060a690();
            break;
        case 0x202:
            fn_006091ef(msg.param);
            // fall through
        default:
            fn_00609cfc(msg);
            break;
        case 0x10007:
            fn_00609bb2();
            break;
        case 0x10035:
            if (m_0x218 != 1) {
                fn_0060a6fd();
                fn_006094a3();
            }
            fn_004d31ed(g_0087b6a0, 0, 0, 0x280, 0x1e0);
            m_0x100.fn_004d288f(g_008443c0)->fn_004d2521(g_0087baa0);
            m_0x290 = true;
            break;
        case 0x10032:
            if (m_0x290) {
                m_0x290 = false;
                fn_004d32c4(g_0087b6a0);
                fn_00609e57(!fn_0060a500()->fn_005ed4ad());
            } else {
                fn_00600ab8()->fn_00600bd5();
            }
            break;
        case 0x1000c:
            fn_0060a730();
            break;
        case 0x10008:
            fn_00609bce();
            break;
        }
    }

    if (g_0091f930.fn_004bda12()) {
        fn_004be3e3();
        fn_004be0d0();
    }
    if (g_0091a298.fn_004bda12())
        fn_004bd534();
    if (fn_0060a500())
        m_0x100.fn_004d269b(g_0087b68c, g_0087b6bc, !fn_0060a500()->fn_005ed4ad());

    fn_0060a8f0_container::iterator it = m_0x1f0.fn_0053aa7a(m_0x218);
    if (it != m_0x1f0.end())
        ((fn_00608493_panel *)(*it).second)->vfunction16();
    for (void **p = m_0x1e0.begin(); p != m_0x1e0.end(); ++p)
        ((fn_00608493_panel *)*p)->vfunction16();
    fn_0060a951_container::iterator it2 = m_0x204.fn_0053aa7a(m_0x220);
    if (it2 != m_0x204.end())
        ((fn_00608493_panel *)m_0x204.fn_0060a951(m_0x220))->vfunction16();
}

// FUNCTION: STARFLEETOP 0x00609077
char *tPanelMgr::vfunction13()
{
    return "PanelMgr";
}
