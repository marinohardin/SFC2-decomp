//	nSwitch__tAddress.h
//
//	A switch address. Only what the rebuilt functions need is declared yet.
//
#if !defined( nSwitch__tAddress_h )
#define nSwitch__tAddress_h

#pragma once

#include "Common/DataStore/Streamable.h"
#include "Common/SmartPtr.h"

template< typename tnResult > class tCallback;

namespace nSwitch
{

	// HYPOTHESIS: RTTI names nSwitch::tAddress. The objects the switch sends to are held by
	// smart pointers whose tRefCount sits at +0xc, after a tStreamable (0x0056e124, 0x00565464);
	// that they are addresses is a guess.
	class tAddress : public nDataStore::tStreamable, public tRefCount
	{
	public:
		// Name from RTTI. unsorted/fn_0057a96e_info.h stands in for it where its layout matters.
		class tStatusChangeInfo;

		// HYPOTHESIS: the constructor 0x00716a30, which the push matched mission response's
		// StreamIn calls on a new address; the object is 0x48 bytes.
		tAddress();
		tAddress( const tAddress& copy );	// 0x00716d70, which 0x005ec491 calls to pass an address by value
		// HYPOTHESIS: 0x00716be0, called by the object directory's slot 15 (0x00728730) with its
		// switch's number, the number slot 25 gives out and a flag; the names are not recovered.
		tAddress( long param_1, int32u param_2, bool param_3 );
		virtual	~tAddress();	// 0x00716f00
		void* scalar_deleting_destructor(unsigned char flags);

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: 0x00717a90, called on the address a response holds before it is written
		// and after it is read; its meaning is not recovered.
		bool fn_00717a90();
		// HYPOTHESIS: 0x00717300 and 0x00717440 return what the directory's log lines print as
		// the address's SwitchID and ObjectID.
		int fn_00717300();
		int fn_00717440();
		// HYPOTHESIS: 0x00717d90, called with the number a procedure keeps for the callback it
		// registered with the address (-1 for none), when the procedure is destroyed.
		void fn_00717d90( int32 param_1 );
		// HYPOTHESIS: 0x00717ec0, which the object directory's slot 11 (0x00728120) calls with its
		// own argument on the addresses it keeps.
		void fn_00717ec0( int32u param_1 );
		// HYPOTHESIS: 0x00717950, tested by the map panel (0x005e64ea).
		bool fn_00717950();
		// HYPOTHESIS: 0x00717bf0 registers a callback for the address's status changes and
		// returns its number; the map panel's constructor (0x005e4dec) passes true.
		int32 fn_00717bf0( tCallback< tStatusChangeInfo >* callback, bool param_2 );

	protected:
		// HYPOTHESIS: the object is 0x48 bytes (the push matched mission response allocates that
		// many); its members are not recovered.
		int8u field_14[0x48 - 0x14];
	};

};

// Defined in unsorted/fn_00551000.cpp (0x005513ca).
template<> nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr );

#endif
