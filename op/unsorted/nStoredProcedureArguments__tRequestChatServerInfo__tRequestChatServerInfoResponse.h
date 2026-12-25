//	nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtRequestChatServerInfo@nStoredProcedureArguments@@,
//	base nSwitch::tRequestWithResponse, vftable 0x007b1d54, constructors 0x0055dbdf and
//	0x0055dc0d, destructor 0x0055dc61) and its nested response
//	(.?AVtRequestChatServerInfoResponse@tRequestChatServerInfo@nStoredProcedureArguments@@,
//	base nSwitch::tResponse, vftable 0x007b4518, constructor 0x005c88e8, destructor 0x005c8950).
//	The request is declared nowhere else, so it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse_h )
#define nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse_h

#include "Common/DateAndTime.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_0055dca2_tree.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/nChat__tServerInfo.h"

#include <map>
#include <string>

// MATCH-ONLY: a comparison of its own for the response's map. Its tree's destructor (0x005c8a22) is
// another body than the one of tVerification's map (0x005d0dd4), so the two are different types.
struct fn_005c8a22_less : public std::less<std::string> {};
typedef std::map<std::string, int, fn_005c8a22_less>::_Imp fn_005c8a22_tree;

// MATCH-ONLY: reaches the protected set-up of the tree whose body the constructor calls (0x0055fd14).
struct fn_0055fd14_access : public fn_0055dd78_tree
{
	void init() { _Init(); }
};

// MATCH-ONLY: the two bodies the linker shares with other trees, called by the names they are
// claimed under.
template<> inline void fn_005c8a22_tree::_Init()
{
	( (fn_0055fd14_access*)this )->init();
}
template<> inline fn_005c8a22_tree::~_Tree()
{
	( (fn_0055dca2_tree*)this )->fn_0055dca2_tree::~fn_0055dca2_tree();
}

namespace nStoredProcedureArguments
{

// The request's stream slots are 0x0055f8b1 and 0x0055f8bd, shared with tCauseTurnBreak: the
// base's only, so it has no member of its own.
class tRequestChatServerInfo : public nSwitch::tRequestWithResponse
{
public:
	// The base is nSwitch::tResponse (RTTI; the constructor calls 0x00716230). HYPOTHESIS:
	// vfunction2 and vfunction3 are its StreamOut and StreamIn overrides; renaming them would
	// change their recorded symbols.
	class tRequestChatServerInfoResponse : public nSwitch::tResponse
	{
	public:
		tRequestChatServerInfoResponse();
		// The destructor is the compiler's: 0x005c8950 stores no vtable.

		virtual void vfunction2( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );

	protected:
		nChat::tServerInfo f10;
		std::string f60;
		// HYPOTHESIS: the key and value types; the constructor calls the tree's _Init 0x0055fd14,
		// whose nodes hold a 0x14-byte value.
		std::map<std::string, int, fn_005c8a22_less> f70;
	};

	// 0x0055dbdf and 0x0055dc0d; the second hands both arguments to the base.
	tRequestChatServerInfo();
	tRequestChatServerInfo( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
	virtual ~tRequestChatServerInfo();

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
};

}

typedef char nStoredProcedureArguments_tRequestChatServerInfo_size_is_0x18[ sizeof( nStoredProcedureArguments::tRequestChatServerInfo ) == 0x18 ? 1 : -1 ];
// HYPOTHESIS: the response's size; no member streams after the map (0x14 bytes, op/xtree).
typedef char nStoredProcedureArguments_tRequestChatServerInfoResponse_size_is_0x84[ sizeof( nStoredProcedureArguments::tRequestChatServerInfo::tRequestChatServerInfoResponse ) == 0x84 ? 1 : -1 ];

#endif
