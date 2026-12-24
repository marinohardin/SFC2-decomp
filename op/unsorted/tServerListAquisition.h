// unsorted/tServerListAquisition.h

#if !defined( tServerListAquisition_h )
#define tServerListAquisition_h

#include "Common/Callback.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_00460c1d_class.h"

#include <string>
#include <vector>

class tHeartbeatTimer;
struct fn_005dc089_elem;

// Names from RTTI: the vftable at 0x0079e91c names tServerInfo, and the one at 0x007b4c18, which
// the constructor stores in the callback it makes on itself, names this class.
// HYPOTHESIS: the layout follows the constructor and the destructor; the member names are not
// recovered. fn_005db2da_owner is this class under the name other members were claimed with.
class tServerListAquisition
{
public:
	class tServerInfo;

	tServerListAquisition();
	~tServerListAquisition();

	void fn_005db155();
	std::vector< fn_005dc089_elem > fn_005db1d5();
	void fn_005db300();

	void*	m_00;
	void*	m_04;
	fn_00460c1d_class	m_08;
	long	m_18;
	bool	m_1c;
	bool	m_1d;
	std::string	m_20;
	std::string	m_30;
	tOptex	m_40;
	tHeartbeatTimer*	m_54;
	tCallback<unsigned long>*	m_58;
	int	m_5c;
};

#endif
