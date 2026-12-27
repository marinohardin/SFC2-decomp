//	nSwitch__tFindUniqueName.h
//
//	Names from the exe's RTTI: the request that looks a unique name up (vftable 0x007bbb30) and its
//	response (vftable 0x007bb984, base tStreamable).
//
#if !defined( nSwitch__tFindUniqueName_h )
#define nSwitch__tFindUniqueName_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"

// The constructor is 0x0072ead0. The vtable's deleting destructor is a folded one, so nothing
// shows whether the class declares a destructor.
namespace nSwitch { class tFindUniqueName : public tRequestWithResponse
	{
	public:
		class tResponse;

		tFindUniqueName();
		// The reply address and the reply's flags, as the base's constructor (0x00716370).
		tFindUniqueName( tSmartPtr<tAddress> replyAddress, int32 param_2 );	// 0x0072eb40
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0072ebd0
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0072ebf0

	protected:
		// HYPOTHESIS: the handler 0x007232f0 reads the name and 0x00724d70 fills it; how the
		// original reaches it is unknown.
		friend class tCentralObjectDirectory;
		friend class tProxyObjectDirectory;

		tUniqueName field_18;
	};
}

// HYPOTHESIS: 0x48, the end of the last member; no allocation confirms it.
typedef char nSwitch_tFindUniqueName_size_is_0x48[ sizeof( nSwitch::tFindUniqueName ) == 0x48 ? 1 : -1 ];

// The destructor 0x00723680 stores no vtable pointer, as only VC6's implicit destructor does, so
// the class declares none.
namespace nSwitch { class tFindUniqueName::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0072ea70
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0072eaa0

	protected:
		// HYPOTHESIS: the handler 0x00724fc0 reads both members and 0x007232f0 fills them; how the
		// original reaches them is unknown.
		friend class tCentralObjectDirectory;
		friend class tProxyObjectDirectory;

		tUniqueName field_0c;
		tAddress field_3c;
	};
}

// HYPOTHESIS: 0x84, as nSwitch::tUniqueNameReplaced.
typedef char nSwitch_tFindUniqueName_tResponse_size_is_0x84[ sizeof( nSwitch::tFindUniqueName::tResponse ) == 0x84 ? 1 : -1 ];

#endif
