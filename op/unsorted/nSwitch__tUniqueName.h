//	nSwitch__tUniqueName.h
//
//	Name from the exe's RTTI (.?AVtUniqueName@nSwitch@@), a tStreamable. The constructor is
//	0x00714da0 (no argument; it precedes the scalar deleting destructor 0x00714f10).
//	HYPOTHESIS: size 0x34, from the request that holds one at +0x18 in the map initialize
//	procedure's stack frame. The constructor builds 0x30 bytes at +0x7c of nSwitch::tDataHandler,
//	whose next member is at +0xac, and at +0x54 of tNotify, whose word at +0x84 0x00547a28 reads,
//	so the class is probably 0x30 bytes and that request has a word of its own after it.
//
#if !defined( nSwitch__tUniqueName_h )
#define nSwitch__tUniqueName_h

#include "Common/DataStore/Streamable.h"

namespace nSwitch
{

	class tUniqueName : public nDataStore::tStreamable
	{
	public:
		tUniqueName();										// STARFLEETOP 0x00714da0
		// HYPOTHESIS: 0x00715380, which tNotify's copy constructor calls on this member.
		tUniqueName( const tUniqueName& copy );
		virtual ~tUniqueName();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: members not recovered.
		int8u field_0c[0x28];
	};

};

typedef char nSwitch_tUniqueName_size_is_0x34[ sizeof( nSwitch::tUniqueName ) == 0x34 ? 1 : -1 ];

#endif
