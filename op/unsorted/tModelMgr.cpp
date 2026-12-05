#include <list>
#include <map>
#include "Common/Crypto/CRC32.h"

// The base is tCRC32 by RTTI; the constructor calls tCRC32's and stores the vtable 0x007983cc.
class tModelMgr : public tCRC32
{
public:
	tModelMgr();
	virtual ~tModelMgr();

	// HYPOTHESIS: element, key and value types; the constructor builds a list at +0x404 (_Buynode
	// 0x0042d9c8) and a map at +0x410 (_Init 0x0055fd14), neither of which tells the types.
	std::list<int>		f_404;
	std::map<int, int>	f_410;
	int					f_424;
};

// FUNCTION: STARFLEETOP 0x0042d51d
tModelMgr::tModelMgr()
{
	f_424 = 0xdeadbeef;
}
