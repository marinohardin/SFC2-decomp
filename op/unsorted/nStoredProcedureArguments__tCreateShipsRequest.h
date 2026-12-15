//	nStoredProcedureArguments__tCreateShipsRequest.h
//
//	The request that creates ships, and its response (RTTI names both; vftables 0x007b1a84 and
//	0x007b1a74).
//
#if !defined( nStoredProcedureArguments__tCreateShipsRequest_h )
#define nStoredProcedureArguments__tCreateShipsRequest_h

#pragma once

#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: element type and container are unnamed in the exe; layout from the bytes.
// Probably std::vector<tMetaSpecLoader::tCreateShipParams> (0x24-byte elements; the request's
// constructor 0x00557b0a copies the argument with fn_00557842 and destroys it with
// fn_005578b0), kept as it is while 0x005578b0 is exact under this name.
class fn_005578b0_Element
{
public:
	virtual ~fn_005578b0_Element();
	int m04[8];
};

class fn_005578b0_Vector
{
public:
	// MATCH-ONLY: the default constructor of the standard vector, inlined at 0x00557aa4; its
	// empty allocator's copy is the byte stored at +0.
	fn_005578b0_Vector( const std::allocator<fn_005578b0_Element>& al = std::allocator<fn_005578b0_Element>() ) : m00( al ), m04( 0 ), m08( 0 ), m0c( 0 ) {}
	// 0x00557842: the copy constructor, called out of line by the request's constructor 0x00557b0a.
	fn_005578b0_Vector( const fn_005578b0_Vector& other );
	~fn_005578b0_Vector() { fn_005578b0(); }
	void fn_005578b0();
	std::allocator<fn_005578b0_Element> m00;
	fn_005578b0_Element* m04;
	fn_005578b0_Element* m08;
	fn_005578b0_Element* m0c;
};

// 0x00557c15 (cdecl, two arguments, returns the output): writes the request's vector.
// HYPOTHESIS: it is the operator<< of that vector; it keeps this name while the element
// type is unnamed.
nDataStore::tOutput& fn_00557c15( nDataStore::tOutput& output, const fn_005578b0_Vector& value );

namespace nStoredProcedureArguments
{
	// Layout from the constructors 0x00557aa4 (default) and 0x00557b0a, and the stream
	// functions 0x00557bac / 0x00557be0 (+0x18 through tOutput's unsigned long operator, then
	// the vector at +0x2c and the ID at +0x1c). Names unknown.
	class tCreateShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// 0x005579e3 (ret 8): the request answered and the IDs of the ships created; the ID at
		// +0x20 is copied from the request's ID (the getter shared with tSellShipRequest,
		// fn_0055e613). 0x00557978 is the default constructor. 0x005577ba, the destructor, is
		// the compiler's: it stores no vtable pointer.
		class tCreateShipsResponse : public nSwitch::tResponse
		{
		public:
			tCreateShipsResponse();
			tCreateShipsResponse( const tCreateShipsRequest* pRequest, const std::vector<nDatabase::tID>& ids );

			// 0x00557a4e and 0x00557a79: the vector at +0x10, then the ID at +0x20.
			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			std::vector<nDatabase::tID> field_10;
			nDatabase::tID field_20;
		};

		tCreateShipsRequest();
		// HYPOTHESIS: 0x00557b0a (ret 0x2c): the reply address and one dword go to
		// tRequestWithResponse's constructor (0x00716370); +0x18, the parameters by value
		// (0x10 bytes) and the ID by value follow.
		tCreateShipsRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, int32u param_3, fn_005578b0_Vector params, nDatabase::tID id );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		int32u field_18;
		nDatabase::tID field_1c;
		fn_005578b0_Vector field_2c;
	};
}

typedef char nStoredProcedureArguments_tCreateShipsRequest_size_is_0x3c[ sizeof( nStoredProcedureArguments::tCreateShipsRequest ) == 0x3c ? 1 : -1 ];
typedef char nStoredProcedureArguments_tCreateShipsResponse_size_is_0x30[ sizeof( nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsResponse ) == 0x30 ? 1 : -1 ];

#endif
