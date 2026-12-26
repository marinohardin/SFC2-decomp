//	tMissionMatcherCtlrS.h: tMissionMatcherCtlrS, the server's mission matcher.
// Evidence:  class (RTTI: base tObject, vftable 0x007b30e4; original file unknown)

#ifndef tMissionMatcherCtlrS_h
#define tMissionMatcherCtlrS_h 1

#include <list>
#include <string>
#include <vector>

#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00585bde_owner.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/tObject_00583828.h"
#include "unsorted/tServCharacter.h"

// The destructor is specialized in unsorted/fn_00583000.cpp.
template<> std::vector<fn_0053d60f_arg>::~vector();

// The out-of-line copy is in unsorted/fn_00583000.cpp (0x00583292).
template<> std::list<tServCharacter>::_Nodeptr std::list<tServCharacter>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

class fn_0053f25c_owner;
class tMissionMatcherRelayS;

// The destructor is out of line in the original (0x0057a5be, in unsorted/fn_0057A000.cpp).
template<> std::list<tNewsStory>::~list();

// MATCH-ONLY: the list of tServCharacter at +0x1d0, for 0x00582a19 and 0x00582b09. It is built and
// destroyed as std::list is: an allocator byte, a head node from 0x00583292 and a size. The
// destructor the linker kept is named after list<tNewsStory>, so it is called by that name, as
// fn_0054dc44_list in unsorted/fn_0054dc44_list.h does.
class fn_00582a19_list
{
public:
    struct tNode
    {
        tNode* next;
        tNode* prev;
        char value[sizeof( tServCharacter )];
    };

    fn_00582a19_list( const std::allocator<tServCharacter>& allocator = std::allocator<tServCharacter>() )
        : field_0( allocator ), head( fn_00583292( 0, 0 ) ), size( 0 ) {}
    __forceinline ~fn_00582a19_list() { ( (std::list<tNewsStory>*)this )->~list(); }

    tNode* fn_00583292( tNode* next, tNode* prev );

    std::allocator<tServCharacter> field_0;
    tNode* head;
    int size;
};

// MATCH-ONLY: the wrapper of the campaign info (tSingleAccessWrapper<tCampaignInfo>), for
// 0x00582a19 and 0x00582b09. The exe folds its constructor from a pointer with the one claimed as
// tObject_00583828's, so the member is built through that name (which builds the optex too) and
// destroyed as the SDK's is, as fn_005c8efd_wrapper in unsorted/tChatCtlrS.h does.
class fn_00582a19_wrapper
{
public:
    class tLock
    {
    public:
        tLock( void* pointer ) { ( (tObject_00583828*)( (void**)this - 1 ) )->tObject_00583828::tObject_00583828( pointer ); }
        __forceinline ~tLock() { ( (tOptex*)this )->~tOptex(); }

        char m_00[sizeof( tOptex )];
    };

    fn_00582a19_wrapper( tCampaignInfo* pointer ) : m_04( pointer ) {}
    __forceinline ~fn_00582a19_wrapper() { Delete(); }
    void Delete() { ( (tSingleAccessWrapper<tCampaignInfo>*)this )->Delete(); }

    void* m_00;
    tLock m_04;
};

// The members are placed by the constructor (0x00582a19) and the destructor (0x00582b09).
class tMissionMatcherCtlrS : public tObject
{
public:
    // body at 0x00582a19.
    tMissionMatcherCtlrS();
    // body at 0x00582b09; scalar deleting destructor 0x00582aed.
    virtual ~tMissionMatcherCtlrS();

    // HYPOTHESIS: a member function, as the destructor calls it with this in ecx; it only takes
    // and leaves the lock at +0x08.
    void fn_00582bcf();
    // HYPOTHESIS: the parameters' types; the initialize procedure (0x0057be8d) passes a number and
    // its relay.
    void fn_00582be3(int param_1, tMissionMatcherRelayS* relay);
    // HYPOTHESIS: the settings' string (0x00585ccc) is handed over by value; it adds the mission
    // files' records to field_1e4.
    void fn_00582dfd(std::string path);
    // Fills missions with one entry for each element of field_1e4.
    void fn_00583110(std::vector<tMissionProfile::tMissionInfo>& missions);
    // Points each of the argument's mission profiles at its element of field_1e4.
    void fn_0058319a(fn_0053f25c_owner& param_1);

protected:
    // slot 1 (0x00598e77, shared with tCharacterCtlrS): takes and leaves the lock, returns true.
    virtual bool CheckIntegrity() const;

public:
    mutable tOptex field_08;
    // The settings: 0x00582be3 has it read them (0x00583c5c) and takes its string (0x00585ccc).
    fn_00585bde_owner field_1c;
    // HYPOTHESIS: a list of tServCharacter: the constructor's _Buynode (0x00583292) allocates
    // 0x168 bytes, which is two links and 0x160 bytes, and the list's erase (0x00583342) calls the
    // value's virtual destructor. Its destructor is 0x0057a5be.
    fn_00582a19_list field_1d0;
    // 0x00582be3 sets it to 0, 1 or 2 from its first argument.
    int field_1dc;
    // 0x00582be3 stores its second argument here.
    int field_1e0;
    // The mission files' records (0x00582dfd adds them); its destructor is 0x0058324b.
    std::vector<fn_0053d60f_arg> field_1e4;
    tCurrentTime field_1f4;
    // The constructor (0x00583828) takes a new tCampaignInfo.
    fn_00582a19_wrapper field_224;
};

// 0x005861a2 allocates 0x23c bytes for it.
typedef char tMissionMatcherCtlrS_size_is_0x23c[ sizeof( tMissionMatcherCtlrS ) == 0x23c ? 1 : -1 ];

#endif	// tMissionMatcherCtlrS_h
