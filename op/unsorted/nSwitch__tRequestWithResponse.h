//	nSwitch__tRequestWithResponse.h
//
//	Name from the exe's RTTI (.?AVtRequestWithResponse@nSwitch@@). The base of the stored
//	procedure requests that expect a response. Its destructor is 0x00716400; the map
//	initialize procedure destroys a tMetaMapSizeRequest local through it.
//	HYPOTHESIS: the layout is reconstructed from the accesses of the derived requests' vfunction3
//	(0x0054fa6d, 0x0054ffe5); tAsyncDatabaseProcedure_GetMetaMapHexForUpdate (0x00565464)
//	streams a request in through the tStreamable input operator with no adjustment, so
//	tStreamable is the base at offset 0; the byte the derived vfunction3 read and reset at +8
//	is its fObjectVersion.
//
#if !defined( nSwitch__tRequestWithResponse_h )
#define nSwitch__tRequestWithResponse_h

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/SmartPtr.h"

namespace nSwitch
{
	class tAddress;
	class tResponse;
};

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nSwitch { class tRequestWithResponse : public nDataStore::tStreamable
	{
	public:
		// Both constructors from the RTTI rows. 0x00716320 takes no argument (0x0054b556 and
		// 0x0054c544 push none) and clears +0xc, +0x10 and +0x14. 0x00716370 takes the reply
		// address by value and a second argument (ret 8), sets +0xc and hands both to
		// 0x00716800, which stores the address at +0x10 and the second argument at +0x14.
		// HYPOTHESIS: the second argument's type and meaning are not recovered.
		tRequestWithResponse();
		tRequestWithResponse( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		// Out of line at 0x0059f71d; 0x0059f653 calls it.
		tRequestWithResponse( const tRequestWithResponse& copy );
		virtual ~tRequestWithResponse();
		// Out of line at 0x0059f6eb.
		tRequestWithResponse& operator=( const tRequestWithResponse& copy );
		// Slot 1 of the vftables (0x00716460); the derived requests' StreamOut, such as
		// 0x0054ee75, call it first.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		// In the original this is slot 2, tStreamable's StreamIn, which the derived requests'
		// vfunction3 (for example 0x0054b5e9) override and call first. It keeps the name
		// vfunction3 until every derived request is renamed with it.
		virtual void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: nAsyncMapProcedures::tMoveAIs::vfunction5 calls vftable slot 5 with a
		// response; what slot 3 does is not recovered. Because vfunction3 takes a slot of
		// its own here, one declaration before it puts vfunction6 in slot 5.
		// 0x007168b0 and 0x00716880 send the response to the reply address, through
		// tSwitch::fn_00714000 and fn_00714020, if the byte at +0xc is set.
		virtual void vfunction5( nSwitch::tResponse& response );
		virtual void vfunction6( nSwitch::tResponse& response );
		// Slot 6, vftable offset 0x18: 0x005cb723 tests the byte it returns before it sends its
		// response. HYPOTHESIS: whether a response is expected.
		virtual bool vfunction7();
		// Virtual: 0x00569356 calls them through the vftable (0x00565464 binds them statically
		// on a local request). The first returns, held by a smart pointer, the address the
		// response goes to; the second returns the flags nSwitch::tSwitch::fn_00714020 sends
		// the response with.
		virtual tSmartPtr<nSwitch::tAddress> vfunction8();
		virtual int vfunction9();
		// HYPOTHESIS: 0x00716800 stores the reply address at +0x10 and the second argument at
		// +0x14; the constructor 0x00716370 calls it directly.
		void fn_00716800( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

	protected:
		// HYPOTHESIS: the names. The destructor 0x00716400 releases the smart pointer at +0x10.
		// A byte: 0x00716880 and 0x007168b0 test one byte at +0xc.
		bool field_0c;
		tSmartPtr<nSwitch::tAddress> field_10;
		int32 field_14;
	};

};

// 0x18: the constructors write up to +0x14, and the derived requests' first members are at +0x18.
typedef char nSwitch_tRequestWithResponse_size_is_0x18[ sizeof( nSwitch::tRequestWithResponse ) == 0x18 ? 1 : -1 ];

#endif
