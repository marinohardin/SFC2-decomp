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
#define TPANELMGR_SWITCH_CALLBACK 1	// the class with fn_006093a0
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

// The objects the vector at +0x1e0 points to are panels; the alias keeps the body below as it was.
#include "unsorted/tMetaClientPanel.h"
typedef tMetaClientPanel fn_00607676_panel;

#define SWITCH_UNNAMED_MEMBERS 1
#include "Common/MemberCallback.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_004d26fb_map.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tValueBtn.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it below.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

extern bool g_00c3a688;
extern std::string g_00c3a5b0;	// "cRaceIcons"
extern void *g_0087b684;	// points to "InitialMeta"
extern void *g_0087b68c;	// points to "MetaMainNavigatorRadio"
extern void *g_0087b690;	// points to "MetaSideBarRadio"
extern void *g_0087b69c;	// points to "SinglePlayerBannerBar"
extern void *g_0087b6a4;	// points to "SaveLoad"
extern void *g_0087b6a8;	// points to "SaveGame"
extern void *g_0087b6ac;	// points to "LoadGame"
extern void *g_0087b6b0;	// points to "DeleteGame"
extern void *g_0087b6b4;	// points to "NewSavedGameName"
extern void *g_0087b6d4;	// points to "MetaSideBar_PlayerList"

class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );
void fn_004d3564( const char *psz1, const char *psz2, int n );
// HYPOTHESIS: claimed as returning nothing, but the caller below uses the object it finds.
void fn_004d353e( long arg1, long arg2 );
int __stdcall fn_004d269b( int a, int b, char c );

// Starts the panels: registers for the switch's status, names the controls, makes the panels and
// shows the first one, then tells the notifier that the character is there.
// HYPOTHESIS: the member at +0x100 is the owner of the control maps; the casts name each callee by
// its claim. MATCH-ONLY: so do the casts to tAccessPointer<int, int>.
// FUNCTION: STARFLEETOP 0x006087af
bool tPanelMgr::vfunction2()
{
	m_0x0fc = true;
	if( !m_0x16c )
	{
		m_0x170 = false;
		m_0x16c = (c_tPanelMgr_16c *)new tMemberCallback< tPanelMgr, long >( this, &tPanelMgr::fn_006093a0 );
		(std::list< tCallback< long >* >::iterator &)m_0x168 = nSwitch::tSwitch::fn_00713b20()->fn_00714130( (tCallback< long > *)m_0x16c );
	}
	m_0x1cc = gObject_0090b730.fn_0060ca4f();
	gNetControl.fn_00431821();
	fn_00608766();
	m_0x224 = false;
	m_0x225 = false;
	( (fn_0060a54d_class *)this )->dc_ClearDropLists();

	( (fn_004d27fa_owner *)&m_0x100 )->fn_004d27fa( "ErrorMessage" );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10003, "ConfirmQuit", 0 );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10004, "CancelQuit", 0 );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10005, (const char *)g_0087b6a4, 0 );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10006, (const char *)g_0087b6a8, 0 );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10007, (const char *)g_0087b6ac, 0 );
	( (fn_004d2797_owner *)&m_0x100 )->fn_004d2797( 0x10008, (const char *)g_0087b6b0, 0 );
	( (fn_004d26fb_map *)&m_0x100 )->fn_004d26fb( (int)&m_0x174, (const char *)g_0087b6b4 );

	fn_0060907d();
	fn_006084e4();
	fn_006085bf();
	fn_006082f9();
	g_00c3a688 = true;

	// HYPOTHESIS: the container at +0x1f0 is the library's map; its iterator's operator* gives the
	// address of the pair, as the original computes it.
	typedef std::map< long, tMetaClientPanel * > tPanelMap;
	for( tPanelMap::iterator it = ( (tPanelMap &)m_0x1f0 ).begin(); it != ( (tPanelMap &)m_0x1f0 ).end(); ( (fn_0052e144_Iterator &)it ).fn_0052e144() )
	{
		( (fn_0060a54d_class *)this )->dc_EnablePanelButton( (*it).second, (*it).second->dc_IsButtonEnabled() );
	}

	if( m_0x218 == -1 )
		m_0x218 = 0;
	int current = m_0x218;
	m_0x218 = -1;
	fn_004d3564( (const char *)g_0087b684, (const char *)g_0087b68c, current + 1 );
	dc_EnterSelectedNavigatorPanel();

	tValueBtn *icons = dynamic_cast<tValueBtn *>( ( (tVisObject *(*)( long, long ))fn_004d353e )( (long)g_0087b684, (long)g_00c3a5b0.c_str() ) );
	if( icons )
	{
		icons->vfunction21( ( (fn_0042a480_object &)*(tAccessPointer< int, int > &)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa2b() + 1 );
		icons->fn_004a0384();
		icons->vfunction13();
		icons->vfunction15( true );
	}
	fn_004d3564( (const char *)g_0087b684, g_00c3a5b0.c_str(), 4 );

	for( void **panel = m_0x1e0.begin(); panel != m_0x1e0.end(); ++panel )
		( (tMetaClientPanel *)*panel )->dc_EnterPanel();
	m_0x220 = -1;
	fn_004d3564( (const char *)g_0087b684, (const char *)g_0087b690, 1 );
	if( m_0x1cc == 4 )
	{
		fn_004d3278( (long)g_0087b69c, 0, 0, 0, 0, 800, 600 );
		fn_004d3564( (const char *)g_0087b684, (const char *)g_0087b690, 2 );
	}
	dc_EnterSelectedSideBarPanel();

	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;
	( m_0x100.*enable.member )( (int)g_0087b690, (int)g_0087b6d4, m_0x1cc == 5 );

	tNotifierAgent agent;
	agent.fn_005cbf12( ( (fn_0042a480_object &)*(tAccessPointer< int, int > &)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
	return true;
}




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
    dc_LeaveNavigatorPanel();
    dc_LeaveSideBarPanel();
    dc_CloseSavedGamesWindow();
    for (void **it = m_0x1e0.begin(); it != m_0x1e0.end(); ++it)
        ((fn_00607676_panel *)*it)->dc_LeavePanel();
    if (m_0x1cc == 4)
        fn_004d3306(g_0087b69c);
    m_0x100.fn_004d290d();
    dc_RemoveControlBindings();
    fn_004d32c4(g_0087b684);
    fn_004d3e88();
    return true;
}

#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/c_004bdd0d_Object.h"
#include "unsorted/fn_00607d61_class.h"
#include "unsorted/fn_005ef71a_object.h"
#include "unsorted/tMessageDialog.h"

bool fn_004d31ed(const char *name, int arg, void *p, int width, int height);
void fn_004d32c4(const char *name);
extern const char *g_0087b6a0;	// points to "General_Error"
extern const char *g_0087b688;	// points to "Exit_Meta"
extern void *g_0087b6bc;	// points to "MetaMain_Missions"

class tMatchedMission;
tMatchedMission *fn_005edc3b();
tMessageDialogGlobal *fn_00600ab8();
void fn_004be3e3();
void fn_004be0d0();
void fn_004bd534();

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// Pumps messages through fn_0046aa10: while the flag at +0x170 is set it only waits for
// message 0x10032 (or, the first time, opens a box); otherwise it dispatches each message by id,
// then updates the current panels of the containers at +0x1f0, +0x1e0 and +0x204 through their
// virtual slot 15. The casts name each callee by its claim.
// FUNCTION: STARFLEETOP 0x00608bc7
void tPanelMgr::vfunction3()
{
    fn_0046aa10_message msg;

    if (m_0x224 && vfunction21())
        return;

    if (m_0x170) {
        if (m_0x164) {
            while (fn_0046aa10((c_0046aa10_message *)&msg)) {
                if (msg.id == 0x10032) {
                    m_0x164 = false;
                    fn_004d32c4(g_0087b6a0);
                    vfunction20();
                }
            }
        } else {
            m_0x164 = true;
            fn_004d31ed(g_0087b6a0, 0, 0, 0x280, 0x1e0);
            std::string text("Your connection to the server has been lost.");
            ((fn_004d27fa_owner *)&m_0x100)->fn_004d288f("ErrorMessage")->fn_004d2573(text);
        }
        return;
    }

    ((fn_005ef71a_object *)fn_005edc3b())->fn_005ef71a();
    while (fn_0046aa10((c_0046aa10_message *)&msg)) {
        if ((msg.id == 2 || msg.id == 0x100) && m_0x280.size() != 0) {
            fn_0060abb1_vector::fn_inline_each(m_0x280.begin(), m_0x280.end());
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
                ((fn_00607d61_class *)this)->dc_SelectPanel(m_0x21c);
                break;
            }
            continue;
        }
        switch (msg.id) {
        case 0x10006:
            dc_SaveGame();
            break;
        case 0x10005:
            dc_ShowSavedGames();
            break;
        case 0x10001:
            fn_00600ab8()->fn_00600bd5();
            m_0x21c = ((fn_00607d61_class *)fn_00607d61())->dc_GetCurrentPanelNumber();
            ((fn_00607d61_class *)this)->dc_SelectPanel(5);
            dc_EnterSelectedNavigatorPanel();
            fn_004d31ed(g_0087b688, 0, 0, 0x280, 0x1e0);
            m_0x225 = true;
            break;
        case 0x10000:
            dc_EnterSelectedNavigatorPanel();
            break;
        case 0x202:
            dc_SelectSavedGame(msg.param);
            dc_PassMessageToPanels(msg);
            break;
        case 0x10007:
            fn_00609bb2();
            break;
        case 0x10035:
            if (m_0x218 != 1) {
                dc_LeaveNavigatorPanel();
                dc_CloseSavedGamesWindow();
            }
            fn_004d31ed(g_0087b6a0, 0, 0, 0x280, 0x1e0);
            ((fn_004d27fa_owner *)&m_0x100)->fn_004d288f("ErrorMessage")->fn_004d2521("You have been drafted into a mission...");
            m_0x290 = true;
            break;
        case 0x10032:
            if (m_0x290) {
                m_0x290 = false;
                fn_004d32c4(g_0087b6a0);
                if (dc_GetMissionPanel()->fn_005ed4ad())
                    ((fn_00607d61_class *)this)->dc_SelectPanel(0);
                else
                    ((fn_00607d61_class *)this)->dc_SelectPanel(1);
            } else {
                fn_00600ab8()->fn_00600bd5();
            }
            break;
        case 0x1000c:
            dc_EnterSelectedSideBarPanel();
            break;
        case 0x10008:
            dc_DeleteSelectedGame();
            break;
        default:
            dc_PassMessageToPanels(msg);
            break;
        }
    }

    if (((c_004bd805_Object *)&g_004bdd0d_Object)->fn_004bda12()) {
        fn_004be3e3();
        fn_004be0d0();
    }
    if (g_004bd805_Object.fn_004bda12())
        fn_004bd534();
    if (dc_GetMissionPanel()) {
        // MATCH-ONLY: as in vfunction2, 0x004d269b ignores the object loaded into ecx for it.
        union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
        enable.plain = ::fn_004d269b;
        if (dc_GetMissionPanel()->fn_005ed4ad())
            (m_0x100.*enable.member)((int)g_0087b68c, (int)g_0087b6bc, 0);
        else
            (m_0x100.*enable.member)((int)g_0087b68c, (int)g_0087b6bc, 1);
    }

    fn_0053aa7a_tree::iterator it = ((fn_0053aa7a_tree *)&m_0x1f0)->find(*(const long *)&m_0x218);
    if (it != ((fn_0053aa7a_tree *)&m_0x1f0)->end())
        (*(tMetaClientPanel **)&(*it).second)->fn_slot15();
    for (void **p = m_0x1e0.begin(); p != m_0x1e0.end(); ++p)
        ((tMetaClientPanel *)*p)->fn_slot15();
    fn_0053aa7a_tree::iterator it2 = ((fn_0053aa7a_tree *)&m_0x204)->find(*(const long *)&m_0x220);
    if (it2 != ((fn_0053aa7a_tree *)&m_0x204)->end())
        ((tMetaClientPanel *)m_0x204.fn_0060a951(m_0x220))->fn_slot15();
}

// FUNCTION: STARFLEETOP 0x00609077
char *tPanelMgr::vfunction13()
{
    return "PanelMgr";
}
