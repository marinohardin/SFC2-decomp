//	tPanelMgr.h: tPanelMgr, the game state that runs the panels of the multiplayer client.
// Evidence:  class (RTTI: tPanelMgr is a tGameState; vftable 0x007b62a8, destructor 0x00607faa;
// original file unknown)

#ifndef tPanelMgr_h
#define tPanelMgr_h 1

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
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/tDropListData.h"
#include "unsorted/tMetaClientBriefing.h"
#include "unsorted/tValueI.h"
#include <string>
#include <vector>
#include "Tiger/tstring.h"
// HYPOTHESIS: the 16-byte container at tPanelMgr+0x1f0, keyed by an int and holding one 32-bit
// value per key; only its index operator (0x0060a8f0), its clear (0x0060ab15) and its iterator's
// increment (0x0052e144) are known. The layout is that of a balanced tree: a head node at +0x04
// whose left link is the first node; each node holds its key at +0x0c and its value at +0x10.
// Its iterator is defined after it, out of the class.
struct c_tPanelMgr_tree_node {
    c_tPanelMgr_tree_node *left;
    c_tPanelMgr_tree_node *parent;
    c_tPanelMgr_tree_node *right;
    int first;
    void *second;
};

// MATCH-ONLY: the library's _Tree below its map: the two inline constructors, one inside the other,
// are what the compiler counts when it decides which later members' constructors to call
// (0x00607dd4). The set-up is claimed as fn_0042511e_tree's (0x0042511e).
struct c_tPanelMgr_tree {
    explicit c_tPanelMgr_tree(const std::less<int> &pred, bool multi, const std::allocator<int> &al)
        : m_alloc(al), m_comp(pred), m_multi(multi) { ((fn_0042511e_tree *)this)->fn_0042511e(); }
    std::allocator<int> m_alloc;
    std::less<int> m_comp;
    c_tPanelMgr_tree_node *m_head;
    c_tPanelMgr_tree_node *m_nil;
    bool m_multi;
};

struct fn_0060a8f0_container : public c_tPanelMgr_tree {
    typedef c_tPanelMgr_tree_node node;
    class iterator;
    explicit fn_0060a8f0_container(const std::less<int> &pred = std::less<int>(), const std::allocator<int> &al = std::allocator<int>())
        : c_tPanelMgr_tree(pred, false, al) {}
    ~fn_0060a8f0_container();	// 0x0060a919
    void *&fn_0060a8f0(const int &key);
    void fn_0060ab15();
    // HYPOTHESIS: find(key); the same function (0x0053aa7a) serves the container at +0x204.
    iterator fn_0053aa7a(const int &key);
    inline iterator begin();
    inline iterator end();
};

class fn_0060a8f0_container::iterator {
public:
    iterator(node *n) : m_node(n) {}
    node &operator*() const { return *m_node; }
    iterator &fn_0052e144();
    iterator &operator++() { return fn_0052e144(); }
    bool operator!=(const iterator &other) const { return m_node != other.m_node; }
    node *m_node;
};

inline fn_0060a8f0_container::iterator fn_0060a8f0_container::begin() { return iterator(m_head->left); }
inline fn_0060a8f0_container::iterator fn_0060a8f0_container::end() { return iterator(m_head); }

// HYPOTHESIS: the 16-byte container at tPanelMgr+0x1d0 has the layout of a VC6 vector of 32-bit
// values (an allocator byte, then first, last and end-of-storage pointers); only its append
// (0x00571a69) and its destructor (0x00571a7a, shared with the member at +0x1e0) are known.
struct fn_00571a69_vector {
    // MATCH-ONLY: the library vector's default constructor, inline.
    explicit fn_00571a69_vector(const std::allocator<void *> &al = std::allocator<void *>())
        : m_allocator(al), m_first(0), m_last(0), m_end(0) {}
    ~fn_00571a69_vector();
    void fn_00571a69(void *const &value);
    // HYPOTHESIS: erase(first, last), returning the iterator after the erased range.
    void **fn_00425ed6(void **first, void **last);
    void **begin() { return m_first; }
    void **end() { return m_last; }
    void clear() { fn_00425ed6(begin(), end()); }
    unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
    std::allocator<void *> m_allocator;
    void **m_first;
    void **m_last;
    void **m_end;
};

// HYPOTHESIS: the vector at tPanelMgr+0x1e0 is laid out like the one at +0x1d0 (and shares its
// destructor, 0x00571a7a) but is erased through its own function (0x00425f12), so it is taken to
// be a vector of another element type. Its append is assumed to be 0x00571a69 as well.
struct fn_00425f12_vector {
    // MATCH-ONLY: the library vector's default constructor, inline.
    explicit fn_00425f12_vector(const std::allocator<void *> &al = std::allocator<void *>())
        : m_allocator(al), m_first(0), m_last(0), m_end(0) {}
    ~fn_00425f12_vector();	// HYPOTHESIS: 0x00571a7a, as for the one at +0x1d0
    void fn_00571a69(void *const &value);
    // HYPOTHESIS: erase(first, last), returning the iterator after the erased range.
    void **fn_00425f12(void **first, void **last);
    void **begin() { return m_first; }
    void **end() { return m_last; }
    void clear() { fn_00425f12(begin(), end()); }
    unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
    std::allocator<void *> m_allocator;
    void **m_first;
    void **m_last;
    void **m_end;
};

// HYPOTHESIS: the container at tPanelMgr+0x204 is keyed by an int and holds one 32-bit value per
// key, like the one at +0x1f0 but with its own index operator (0x0060a951), clear (0x0060ac16)
// and iterator increment (0x0052e1ab); its layout is taken to be that of the one at +0x1f0.
struct fn_0060a951_container : public c_tPanelMgr_tree {
    typedef c_tPanelMgr_tree_node node;
    class iterator;
    explicit fn_0060a951_container(const std::less<int> &pred = std::less<int>(), const std::allocator<int> &al = std::allocator<int>())
        : c_tPanelMgr_tree(pred, false, al) {}
    ~fn_0060a951_container();	// 0x0060a97a
    void *&fn_0060a951(const int &key);
    void fn_0060ac16();
    // HYPOTHESIS: find(key), the same function (0x0053aa7a) as the container at +0x1f0 uses.
    iterator fn_0053aa7a(const int &key);
    inline iterator begin();
    inline iterator end();
};

class fn_0060a951_container::iterator {
public:
    iterator(node *n) : m_node(n) {}
    node &operator*() const { return *m_node; }
    iterator &fn_0052e1ab();
    iterator &operator++() { return fn_0052e1ab(); }
    bool operator!=(const iterator &other) const { return m_node != other.m_node; }
    node *m_node;
};

inline fn_0060a951_container::iterator fn_0060a951_container::begin() { return iterator(m_head->left); }
inline fn_0060a951_container::iterator fn_0060a951_container::end() { return iterator(m_head); }

#include "unsorted/fn_004d288f_object.h"

#include "unsorted/fn_004d290d_object.h"

// HYPOTHESIS: a 20-byte element of the vector at tPanelMgr+0x280; only its function 0x0060b3b0
// (taking no argument) is known.
struct fn_0060b3b0_element {
    void fn_0060b3b0();
    char m_0x00[0x14];
};

// HYPOTHESIS: the vector at tPanelMgr+0x280, laid out like the one at +0x1d0 but of 20-byte
// elements; only its erase (0x0060abb1) is known.
struct fn_0060abb1_vector {
    // MATCH-ONLY: the library vector's default constructor, inline.
    explicit fn_0060abb1_vector(const std::allocator<fn_0060b3b0_element> &al = std::allocator<fn_0060b3b0_element>())
        : m_allocator(al), m_first(0), m_last(0), m_end(0) {}
    ~fn_0060abb1_vector();	// 0x0060a9b2
    // HYPOTHESIS: erase(first, last), returning the iterator after the erased range.
    fn_0060b3b0_element *fn_0060abb1(fn_0060b3b0_element *first, fn_0060b3b0_element *last);
    fn_0060b3b0_element *begin() { return m_first; }
    fn_0060b3b0_element *end() { return m_last; }
    unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
    // HYPOTHESIS: calls 0x0060b3b0 on every element of a range.
    static void fn_inline_each(fn_0060b3b0_element *first, fn_0060b3b0_element *last)
    {
        for (; first != last; ++first)
            first->fn_0060b3b0();
    }
    void clear() { fn_0060abb1(begin(), end()); }

    std::allocator<fn_0060b3b0_element> m_allocator;
    fn_0060b3b0_element *m_first;
    fn_0060b3b0_element *m_last;
    fn_0060b3b0_element *m_end;
};

// HYPOTHESIS: the object tPanelMgr::dc_GetMissionPanel returns; only its tests 0x005ed4ad and 0x005ed4b8
// and 0x005ed50e, to which the map panel (0x005e7d80) passes -1 and 0, are known.
class fn_005ed4ad_object {
public:
    bool fn_005ed4ad();
    bool fn_005ed4b8();
    void fn_005ed50e( int param_1, bool param_2 );
};

// HYPOTHESIS: a 32-byte message that fn_0046aa10 fills in: an id, one parameter, and six more
// fields of which three get initial values.
struct fn_0046aa10_message {
    fn_0046aa10_message() : id(0), param(-1), m_0x14(0), m_0x18(-1), m_0x1c(-1) {}
    int id;
    int param;
    int m_0x08;
    int m_0x0c;
    int m_0x10;
    int m_0x14;
    int m_0x18;
    int m_0x1c;
};

// HYPOTHESIS: the member at +0x1b4 is a tree, set up by 0x0042511e and destroyed by 0x0060a8b8; the
// word after it is known from three functions.
struct c_tPanelMgr_1b4
{
	// MATCH-ONLY: the library map's constructor, inline, as for the container at +0x1f0.
	explicit c_tPanelMgr_1b4(const std::less<int> &pred = std::less<int>(), const std::allocator<int> &al = std::allocator<int>())
	{
		*(std::allocator<int> *)&m_00[0] = al;
		*(std::less<int> *)&m_00[1] = pred;
		*(bool *)&m_00[0xc] = false;
		((fn_0042511e_tree *)this)->fn_0042511e();
	}
	~c_tPanelMgr_1b4();
	char m_00[0x14];
	int m_14;	// 0x00609bb2, 0x00609bce
};
// HYPOTHESIS: two 16-bit words the constructor (0x00607dd4) clears together.
struct c_tPanelMgr_27a
{
	c_tPanelMgr_27a() : m_00(0), m_02(0) {}
	short m_00;
	short m_02;
};
struct c_tPanelMgr_22c { virtual ~c_tPanelMgr_22c(); };
struct c_tPanelMgr_16c { virtual ~c_tPanelMgr_16c(); };

// 0x00469d7b (unsorted/tGameState.cpp): assigns the string at 0x0090db10.
void fn_00469d7b(const std::string &s);

// HYPOTHESIS: only members the code touches or the destructor destroys are laid out.
class tPanelMgr : public tGameState {
public:
    tPanelMgr();
    virtual ~tPanelMgr();
    class tClearOnNextClick;
    class tClearOnNextClickScene;
    // The vtable at 0x007b62a8 overrides slots 1, 2, 3, 12 and 14 of tGameState's, named as the
    // vtable export names them (slot N is vfunctionN+1), and adds slots 19 and 20, which
    // 0x00608bc7 calls.
    virtual bool vfunction2();
    virtual void vfunction3();
    virtual bool vfunction4();
    virtual char *vfunction13();
    virtual void vfunction15(c_0046aa10_message *msg);
    virtual void vfunction20();
    virtual bool vfunction21();
    void fn_006082e2();
    void fn_006082f9();
    void fn_00608493();
    void fn_006084e4();
    void fn_0060857a();
    void fn_006085bf();
    void fn_006086e9();
    void fn_00608766();

    void dc_LeaveNavigatorPanel();
    void dc_LeaveSideBarPanel();
#ifdef TPANELMGR_SWITCH_CALLBACK	// MATCH-ONLY: only unsorted/tPanelMgr.cpp sets it; other units keep the class as it was
    // HYPOTHESIS: the callback vfunction2 registers with the switch.
    void fn_006093a0(long result);
#endif
    void dc_OpenSavedGamesWindow();
    void dc_CloseSavedGamesWindow();
    void fn_0060907d();
    void dc_BindDropLists();
    void dc_RemoveControlBindings();
    void dc_SelectPanel(int arg);
    void dc_SaveGame();
    void dc_ShowSavedGames();
    void fn_00609ed4();	// a jump to 0x006094c7
    void dc_EnterSelectedNavigatorPanel();
    void dc_SelectSavedGame(int listBox);
    void dc_PassMessageToPanels(fn_0046aa10_message msg);
    void fn_00609bb2();
    void dc_EnterSelectedSideBarPanel();
    void dc_DeleteSelectedGame();
    // HYPOTHESIS: both are tPanelMgr's: they sit in its code, and 0x00609ecc writes its member
    // at +0x218.
    void dc_ClearCurrentPanel();
    void dc_OpenVesselLibrary(const std::string &name);
    // HYPOTHESIS: tPanelMgr's, like its neighbours; 0x005ebc34 passes it a campaign event's string.
    void dc_CloseSceneOnNextClick(const std::string &name);
    fn_005ed4ad_object *dc_GetMissionPanel();
    // The strings of the four drop lists: 0x0060a672 empties them with tString's own erase.
    std::vector<tString> m_0x00c[4];
    tDropListData m_0x04c[4];
    // HYPOTHESIS: a flag, cleared by vfunction4.
    bool m_0x0fc;
    char m_0x0fd[0x03];
    fn_004d290d_object m_0x100;
    bool m_0x164;
    char m_0x165[0x03];
    // HYPOTHESIS: a word for the switch and an owned object, both released by vfunction20.
    int m_0x168;
    c_tPanelMgr_16c *m_0x16c;
    bool m_0x170;
    char m_0x171[0x03];
    tValueI<tString> m_0x174;
    c_tPanelMgr_1b4 m_0x1b4;
    int m_0x1cc;
    fn_00571a69_vector m_0x1d0;
    fn_00425f12_vector m_0x1e0;
    fn_0060a8f0_container m_0x1f0;
    // HYPOTHESIS: the member at +0x200 is read through an inline accessor; the original loads
    // it into a register and tests it, which a direct comparison of the member does not give.
    int fn_inline_0x200() const { return m_0x200; }
    int m_0x200;
    fn_0060a951_container m_0x204;
    char m_0x214[0x04];
    int m_0x218;
    int m_0x21c;
    int m_0x220;
    bool m_0x224;
    bool m_0x225;
    char m_0x226[0x02];
    int m_0x228;
    tMetaClientBriefing *m_0x22c;
    char m_0x230[0x04];
    tValueI<tString> m_0x234;
    char m_0x274[0x06];
    c_tPanelMgr_27a m_0x27a;
    char m_0x27e[0x02];
    fn_0060abb1_vector m_0x280;
    bool m_0x290;
};

// HYPOTHESIS: the size; the last member read is the flag at +0x290.
typedef char tPanelMgr_size_is_0x294[ sizeof( tPanelMgr ) == 0x294 ? 1 : -1 ];

#endif	// tPanelMgr_h
