// Unit:      unsorted/tChatCtlrS.cpp
// Functions: 0x005c920a to 0x005c9230, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/tChatCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tChatCtlrS.h"
class tObject;
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );

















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
