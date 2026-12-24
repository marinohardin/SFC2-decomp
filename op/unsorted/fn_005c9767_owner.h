//	fn_005c9767_owner.h: shared by unsorted/fn_005C9000.cpp and unsorted/fn_005CA000.cpp.

#if !defined( fn_005c9767_owner_h )
#define fn_005c9767_owner_h 1

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tChatChannel.h"

class fn_0052aad3_Iterator;
struct fn_0052aad3_Node;
namespace nChat { class tChannelSeed; }

// HYPOTHESIS: the owner is unknown; a vector of chat channels behind a single-access wrapper at +0x134, guarded by the optex at +0x14c, takes one more value.
class fn_005c9767_owner
{
public:
	void fn_005c95e7(const char * a1);
	void fn_005c9701(const std::string & a1, const std::string & a2);
	void fn_005c9767(const tChatChannel & a1);
	tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > > fn_005c946c();
	void fn_005ca06f(int a1, nChat::tChannelSeed & seed);
	void fn_005ca22f(int a1);

	// HYPOTHESIS: a tree at +0x8 whose head node pointer is at +0xc; 0x005ca06f passes the address
	// of +0x4c to the call it makes.
	char	pad00[0xc];
	fn_0052aad3_Node *	m_c;
	char	pad10[0x4c - 0x10];
	char	m_4c;
	char	pad4d[0x134 - 0x4d];
	tSingleAccessWrapper< std::vector< tChatChannel > >	m_134;
	tOptex	m_14c;
};

#endif
