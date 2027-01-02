// Unit:      unsorted/tMetaClientChatCtlrC.cpp
// Functions: 0x005f834a to 0x005f8375, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientChatCtlrC.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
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

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The tree destructors claimed in unsorted/fn_005FA000.cpp (0x005fafd2) and
// unsorted/fn_005FB000.cpp (0x005fb033, 0x005fb0e4), declared before their first use.
template<> std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::~_Tree();
template<> std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::~_Tree();
template<> std::_Tree<int, std::pair<const int, std::vector<std::string> >, std::map<int, std::vector<std::string> >::_Kfn, std::less<int>, std::allocator<std::vector<std::string> > >::~_Tree();
// The range erases those destructors expand to call, as their unit has them (0x005fb14e, 0x005fb1e5).
#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_005fb1e5_erase.h"
// MATCH-ONLY: keeps this unit from emitting the trees' other members; unsorted/fn_005FB000.cpp holds them.
extern template class std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >;
extern template class std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >;
extern template class std::_Tree<int, std::pair<const int, std::vector<std::string> >, std::map<int, std::vector<std::string> >::_Kfn, std::less<int>, std::allocator<std::vector<std::string> > >;

// HYPOTHESIS: C functions of the chat library: the first takes the connection, a channel and a
// message, the second ends the connection.
extern "C" void fn_006c2910( void* connection, const char* channel, const char* message );
extern "C" void fn_006c27d0( void* connection );

// FUNCTION: STARFLEETOP 0x005f834a
// FUNCTION: STARFLEETOP 0x005f8375
tMetaClientChatCtlrC::~tMetaClientChatCtlrC()
{
	tOptex::tGuard guard( &field_16c );

	if( field_88 )
	{
		fn_006c2910( field_88, field_cc.c_str(), "" );
		fn_006c2910( field_88, field_dc.c_str(), "" );
		fn_006c27d0( field_88 );
	}

	if( field_180 )
	{
		delete field_180;
		field_180 = 0;
	}
	if( field_184 )
	{
		delete field_184;
		field_184 = 0;
	}
	if( field_188 )
	{
		delete field_188;
		field_188 = 0;
	}
	if( field_18c )
	{
		delete field_18c;
		field_18c = 0;
	}
}
