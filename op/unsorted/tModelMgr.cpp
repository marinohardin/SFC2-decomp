#include <list>
#include <map>
#include "Common/Crypto/CRC32.h"

// MATCH-ONLY: the list's destructor is a specialization in fn_0042D5FF.cpp.
template<> std::list<long>::~list();
// MATCH-ONLY: the list's node allocation is one too.
template<> std::list<long>::_Nodeptr std::list<long>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// The base is tCRC32 by RTTI; the constructor calls tCRC32's and stores the vtable 0x007983cc.
class tModelMgr : public tCRC32
{
public:
	tModelMgr();
	virtual ~tModelMgr();

	// HYPOTHESIS: element, key and value types; the constructor builds a list at +0x404 (_Buynode
	// 0x0042d9c8) and a map at +0x410 (_Init 0x0055fd14), neither of which tells the types. The list's
	// destructor (0x0042d8e8) is not the one tAICaptain's std::list<int> calls (0x005d6a72), so the
	// element is taken to be another 4-byte type, long. The map's
	// tree destructor (0x0042d990) is not the one of std::map<int, int> (0x005fb033), so its value is
	// taken to be another 4-byte type, a pointer.
	std::list<long>		f_404;
	std::map<int, void*>	f_410;
	int					f_424;
};

// FUNCTION: STARFLEETOP 0x0042d51d
tModelMgr::tModelMgr()
{
	f_424 = 0xdeadbeef;
}

// FUNCTION: STARFLEETOP 0x0042d593
// FUNCTION: STARFLEETOP 0x0042d5af
tModelMgr::~tModelMgr()
{
}
