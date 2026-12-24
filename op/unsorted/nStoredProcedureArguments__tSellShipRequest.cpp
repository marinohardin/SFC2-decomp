#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/fn_00558fc6_Tree.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tSupplyDockInfo.h"
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init(); // unsorted/fn_00485000.cpp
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
	  m_1c( param_3 ),
	  m_2c( param_4 )
{
	// HYPOTHESIS: the original stores -1 here before it copies the tIDs, as an initializer of
	// a 32-bit member at +0x18; the header still declares it as bytes for fn_0055e613.
	*reinterpret_cast<int32*>( m_18 ) = -1;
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
