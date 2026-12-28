//	nSwitch__tAddress.h
//
//	A switch address. Only what the rebuilt functions need is declared yet.
//
#if !defined( nSwitch__tAddress_h )
#define nSwitch__tAddress_h

#pragma once

#include "Common/DataStore/Streamable.h"
#include "Common/SmartPtr.h"

// MATCH-ONLY: a unit that uses the members of tAddress defines SWITCH_ADDRESS_MEMBERS first; the
// others see padding of the same size, so that they do not pull in <windows.h> with tOptex.
#ifdef SWITCH_ADDRESS_MEMBERS
#include <vector>
#include "Common/Thread/Optex.h"
// MATCH-ONLY: a unit whose destructor expands ~tOptex may name another type of the same size here
// (unsorted/fn_00429a18_guard.h).
#ifndef SWITCH_ADDRESS_OPTEX
#define SWITCH_ADDRESS_OPTEX tOptex
#endif
#endif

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
		// own argument on the addresses it keeps. An assertion's text names the argument.
		void fn_00717ec0( int32 switchID );
		// HYPOTHESIS: 0x00717950, tested by the map panel (0x005e64ea).
		bool fn_00717950();
#ifdef SWITCH_ADDRESS_COMPARE	// MATCH-ONLY: for the unit that calls it (0x00723700)
		// HYPOTHESIS: 0x00718030 compares two addresses; the name is not recovered.
		bool fn_00718030( const tAddress& compare );
#endif
		// HYPOTHESIS: 0x00717bf0 registers a callback for the address's status changes and
		// returns its number; the map panel's constructor (0x005e4dec) passes true.
		int32 fn_00717bf0( tCallback< tStatusChangeInfo >* callback, bool param_2 );

		// HYPOTHESIS: 0x007176f0, called by 0x00717bf0 with the callback it has just stored when its
		// second argument is true.
		void fn_007176f0( tCallback< tStatusChangeInfo >* callback );
		// HYPOTHESIS: 0x007178f0, the function the callback at +0x34 calls.
		void fn_007178f0( long result );
		// HYPOTHESIS: 0x00717580, called with 0 by StreamIn when the address is a temporary one and
		// with the other address's flag by 0x00717170, which passes it as a byte.
		void fn_00717580( bool param_1 );
#if defined( SWITCH_ADDRESS_MEMBERS ) || defined( SWITCH_ADDRESS_COMPARE_CONST )	// MATCH-ONLY: seen by the units that use the members, and by the one that calls it (0x0072a110)
		// HYPOTHESIS: 0x00718030 compares the two numbers with the other address's under the lock.
		bool fn_00718030( const tAddress& other ) const;
#endif
#ifdef SWITCH_ADDRESS_COPY	// MATCH-ONLY: set by the units that call or define it; the header is widely included
		// HYPOTHESIS: 0x00717170, which the copy constructor (0x00716d70) calls with its argument. It
		// copies the two numbers and the flag under the lock and returns nothing.
		void fn_00717170( const tAddress& copy );
#endif

	protected:
		// HYPOTHESIS: the object is 0x48 bytes (the push matched mission response allocates that
		// many). The members follow the destructor, 0x00717bf0 and the accessors 0x00717300 and
		// 0x00717440; assertions' texts name fNotifyCallbacks and fTempAddress, the other names are
		// not recovered.
#ifdef SWITCH_ADDRESS_MEMBERS
		mutable SWITCH_ADDRESS_OPTEX field_14;
		int32u field_28;
		int32u field_2c;
		bool fTempAddress;
		tCallback< long >* field_34;
		std::vector< tCallback< tStatusChangeInfo >* > fNotifyCallbacks;
#else
		int8u field_14[0x48 - 0x14];
#endif
	};

};

// Defined in unsorted/fn_00551000.cpp (0x005513ca).
template<> nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr );

#endif
