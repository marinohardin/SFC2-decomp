// Unit:      unsorted/tChatCtlrS.cpp
// Functions: 0x005c920a to 0x005c9230, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0055dca2_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005ca79e_tree.h"
#include "unsorted/nChat__tChannelSeed.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/tChatChannel.h"
#include "unsorted/tMetaMapHex.h"

// The copies other units define: 0x005bd25d, 0x005bd28c, 0x00402d42 and 0x005c8a22.
template<> tSingleAccessWrapper<std::vector<tChatChannel> >::~tSingleAccessWrapper();
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete();
template<> std::vector<std::string>::~vector();
template<> std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::~_Tree();

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// HYPOTHESIS: C functions of the chat library: no unwind state is kept for the string that lives
// across the first call. The first formats "PART %s :%s", the second sends "QUIT :Later!".
extern "C" void fn_006c2910( int32 chat, const char* channel, const char* reason );
extern "C" void fn_006c27d0( int32 chat );

// Name and base from the exe's RTTI (vftable 0x007b4548).
// HYPOTHESIS: the members are placed by the destructor; their names are not recovered.
class tChatCtlrS : public tObject
{
public:
	virtual ~tChatCtlrS();

protected:
	// A map from a chat connection to its channel seeds (a vector of nChat::tChannelSeed*).
	fn_005ca79e_tree		m_008;
	fn_005717f7_vector		m_01c;
	std::string				m_02c;
	std::string				m_03c;
	char					m_04c[0x30];
	nChat::tServerInfo		m_07c;
	std::string				m_0cc;
	std::vector<std::string>	m_0dc;
	char					m_0ec[0x04];
	std::string				m_0f0;
	std::string				m_100;
	std::string				m_110;
	std::map<unsigned long, unsigned long>	m_120;
	tSingleAccessWrapper<std::vector<tChatChannel> >	m_134;
	tOptex					m_14c;
	char					m_160[0x04];
	// Four owned objects. HYPOTHESIS: tObject stands for their types; only the virtual destructor
	// in slot 0 is evidence.
	tObject*				m_164;
	tObject*				m_168;
	tObject*				m_16c;
	tObject*				m_170;
};

// The destructor's last member ends there.
typedef char tChatCtlrS_size_is_0x174[ sizeof( tChatCtlrS ) == 0x174 ? 1 : -1 ];

// MATCH-ONLY: the value of a node of the map at +0x08, the vector the tree's node holds at +0x10.
inline std::vector<nChat::tChannelSeed*>& fn_005c9230_seeds( const fn_0053a6cc_map::iterator& it )
{
	return *(std::vector<nChat::tChannelSeed*>*)&(*it).second;
}

// FUNCTION: STARFLEETOP 0x005c920a
// FUNCTION: STARFLEETOP 0x005c9230
tChatCtlrS::~tChatCtlrS()
{
	tOptex::tGuard guard( &m_14c );

	// MATCH-ONLY: the begin, the increment and the erase are the copies the linker shares among the
	// containers, which are claimed or named for these other types.
	for( fn_0053a6cc_map::iterator it = ( (const fn_0053a6cc_map&)m_008 ).begin();
		it != ( (const fn_0053a6cc_map&)m_008 ).end();
		( (fn_005ca79e_tree::iterator&)it ).fn_0052aad3() )
	{
		std::vector<nChat::tChannelSeed*>::iterator seed;
		for( seed = fn_005c9230_seeds( it ).begin(); seed != fn_005c9230_seeds( it ).end(); ++seed )
		{
			fn_006c2910( (*it).first, (*seed)->fn_005c8ab2().c_str(), "" );
		}
		for( seed = fn_005c9230_seeds( it ).begin(); seed != fn_005c9230_seeds( it ).end(); ++seed )
		{
			delete *seed;
		}
		( (std::vector<tObject*>&)fn_005c9230_seeds( it ) ).clear();
		fn_006c27d0( (*it).first );
	}

	delete m_164;
	m_164 = NULL;
	delete m_168;
	m_168 = NULL;
	delete m_16c;
	m_16c = NULL;
	delete m_170;
	m_170 = NULL;

	m_134.Delete();
}
