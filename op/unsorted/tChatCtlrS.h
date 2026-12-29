//	unsorted/tChatCtlrS.h
//
//	tChatCtlrS, the chat server's controller. Its constructor is in unsorted/tChatCtlrS_005C8EFD.cpp, its
//	destructor in unsorted/tChatCtlrS.cpp.

#if !defined( tChatCtlrS_h )
#define tChatCtlrS_h

#include <map>
#include <string>
#include <vector>

#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_0055dca2_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005ca79e_tree.h"
#include "unsorted/nChat__tChannelSeed.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/tChatChannel.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tObject_00583828.h"

// The copies other units define: 0x005bd25d, 0x005bd28c, 0x00402d42 and 0x005c8a22.
template<> tSingleAccessWrapper<std::vector<tChatChannel> >::~tSingleAccessWrapper();
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete();
template<> std::vector<std::string>::~vector();
template<> std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::~_Tree();

// MATCH-ONLY: the wrapper of the chat channels (tSingleAccessWrapper<std::vector<tChatChannel> >).
// The exe folds its constructor from a pointer with the one claimed as tObject_00583828's, so the
// member is built through that name (which builds the optex too) and destroyed as the SDK's is.
// The __forceinline stands for the SDK template's own destructor, which 0x005c9230 expands.
class fn_005c8efd_wrapper
{
public:
	class tLock
	{
	public:
		tLock( void* pointer ) { ( (tObject_00583828*)( (void**)this - 1 ) )->tObject_00583828::tObject_00583828( pointer ); }
		__forceinline ~tLock() { ( (tOptex*)this )->~tOptex(); }

		char	m_00[sizeof( tOptex )];
	};

	fn_005c8efd_wrapper( std::vector<tChatChannel>* pointer ) : m_04( pointer ) {}
	__forceinline ~fn_005c8efd_wrapper() { Delete(); }
	void Delete() { ( (tSingleAccessWrapper<std::vector<tChatChannel> >*)this )->Delete(); }

	void*	m_00;
	tLock	m_04;
};

class fn_005ca342_owner;

// HYPOTHESIS: the chat library's callbacks, with the object they are handed in the last word. The
// first is 0x005ca563; eight are empty functions of their own, which the linker folded at
// 0x005d80e0. Their parameters are not known, only that no two are one function (the constructor
// stores each address by itself), so the types here merely differ.
struct fn_005c8efd_callbacks
{
	void	(*m_00)( int, int, int, int, int, fn_005ca342_owner* );
	void	(*m_04)( void* );
	void	(*m_08)( void*, void* );
	void	(*m_0c)( void*, void*, void* );
	void	(*m_10)( void*, void*, void*, void* );
	void	(*m_14)( void*, void*, void*, void*, void* );
	void	(*m_18)( void*, void*, void*, void*, void*, void* );
	void	(*m_1c)( void*, void*, void*, void*, void*, void*, void* );
	void	(*m_20)( void*, void*, void*, void*, void*, void*, void*, void* );
	void*	m_24;
	void*	m_28;
	void*	m_2c;
};

// Name and base from the exe's RTTI (vftable 0x007b4548).
// HYPOTHESIS: the members are placed by the constructor and the destructor; their names are not
// recovered.
class tChatCtlrS : public tObject
{
public:
	tChatCtlrS();
	virtual ~tChatCtlrS();

	void fn_005c991d();
	// HYPOTHESIS: the result is an unsigned long, by the stream operator the constructor hands it to.
	unsigned long fn_005ca1ab( const std::string& name );
	// The callback the constructor puts in m_170; the one in m_168 is claimed as
	// fn_005c9767_owner::fn_005ca22f.
	void fn_005ca294( int32u context );

protected:
	// A map from a chat connection to its channel seeds (a vector of nChat::tChannelSeed*).
	fn_005ca79e_tree		m_008;
	fn_005717f7_vector		m_01c;
	std::string				m_02c;
	std::string				m_03c;
	fn_005c8efd_callbacks	m_04c;
	nChat::tServerInfo		m_07c;
	std::string				m_0cc;
	std::vector<std::string>	m_0dc;
	long					m_0ec;	// the setting "Chat/Server/NumChannelsPerNick"
	std::string				m_0f0;
	std::string				m_100;
	std::string				m_110;
	std::map<unsigned long, unsigned long>	m_120;
	fn_005c8efd_wrapper		m_134;
	tOptex					m_14c;
	int						m_160;
	// Two timers and the callbacks they signal (vftable 0x007b4538).
	tHeartbeatTimer*		m_164;
	tTimer::iTimerCallback*	m_168;
	tHeartbeatTimer*		m_16c;
	tTimer::iTimerCallback*	m_170;
};

// The destructor's last member ends there.
typedef char tChatCtlrS_size_is_0x174[ sizeof( tChatCtlrS ) == 0x174 ? 1 : -1 ];

#endif
