//	SellShipRequest.cpp
//
//	The request that trades in a ship, and its response.
//
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/nStoredProcedureArguments__tSellShipRequest__tSellShipResponse.h"
#include "unsorted/fn_00558fc6_Tree.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tSupplyDockInfo.h"

template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init(); // unsorted/fn_00485000.cpp
#include "unsorted/fn_00485818_init.h"	// the other map's

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00559ccd _$E19
fn_004bd431_Object g_00559ccd_object;

// FUNCTION: STARFLEETOP 0x00559cd9
nStoredProcedureArguments::tSellShipRequest::tSellShipResponse::tSellShipResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00559d15 ??_GtSellShipResponse@tSellShipRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00559d31 ??1tSellShipResponse@tSellShipRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00559d66
tSellShipRequest::tSellShipRequest()
{
}

// The original declares no destructor: the one at 0x00559e17 stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00559dfb
// MATCH-ONLY: the compiler's scalar deleting destructor, written out as a member.
tSellShipRequest* tSellShipRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tSellShipRequest::~tSellShipRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00559e17 ??1tSellShipRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00559e7f
tSellShipRequest::tSellShipRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  field_18( -1 ),
	  m_1c( param_3 ),
	  m_2c( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x00559f6e
tSellShipRequest::tSellShipRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4, const std::map< std::string, double >& param_5, const std::map< std::string, double >& param_6, const std::map< std::string, float >& param_7 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  field_18( -1 ),
	  m_1c( param_3 ),
	  m_2c( param_4 ),
	  m_3c( param_5 ),
	  m_50( param_6 ),
	  m_64( param_7 )
{
}

// FUNCTION: STARFLEETOP 0x0055a089
void tSellShipRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );

	// HYPOTHESIS: 0x0055977b and 0x0055a236 write the maps here, though the symbol table types
	// them on tInput; the casts only name those symbols.
	fn_0055a236(
		fn_0055977b(
			fn_0055977b(
				reinterpret_cast<nDataStore::tInput&>( output << *reinterpret_cast<const int32u*>( m_18 ) << m_1c << m_2c ),
				const_cast<std::map< std::string, double >*>( &m_3c ) ),
			const_cast<std::map< std::string, double >*>( &m_50 ) ),
		const_cast<std::map< std::string, float >*>( &m_64 ) );
}

// FUNCTION: STARFLEETOP 0x0055a0e1
void tSellShipRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	fn_0055a297(
		fn_005597df(
			fn_005597df(
				input >> *reinterpret_cast<int32*>( m_18 ) >> m_1c >> m_2c,
				&m_3c ),
			&m_50 ),
		&m_64 );
}

};

// FUNCTION: STARFLEETOP 0x0055a13a
double tTradeInRates::fGetRate( const std::string& shipClass )
{
	std::map< std::string, double >::iterator rate = fTradeInRates.find( shipClass );
#line 159
	validate( rate != fTradeInRates.end() );
	return rate->second;
}
#line 117

// FUNCTION: STARFLEETOP 0x0055a18e
double tShipRepairRates::fGetRate( fShipRepairRateNode* rate )
{
	fRepairRates.find( &rate, (int)rate );
#line 170
	validate( rate != fRepairRates.end() );
	return rate->fRate;
}
#line 127

// FUNCTION: STARFLEETOP 0x0055a1e2
double* tShipItemRates::fGetRateAddress( fShipRepairRateNode* rate )
{
	fItemRates.find( &rate, (int)rate );
#line 181
	validate( rate != fItemRates.end() );
	return &rate->fRate;
}
