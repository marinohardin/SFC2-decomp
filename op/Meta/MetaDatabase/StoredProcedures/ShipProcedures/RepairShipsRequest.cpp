//	RepairShipsRequest.cpp
//
//	The request that repairs a character's ships, and its response's constructor.
//
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/fn_00558fc6_Tree.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/BaseException.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse.h"	// last: VC6 crashes when it comes before the others

template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init(); // unsorted/fn_00485000.cpp

// unsorted/fn_0053D691.cpp
nDataStore::tOutput& fn_0053d6fe( nDataStore::tOutput& output, const fn_0042b0fd_owner& value );
namespace nDataStore
{
template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value );
};

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00559429 _$E26
fn_004bd431_Object g_00559429_object;

// FUNCTION: STARFLEETOP 0x00559435
nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse::tRepairShipsResponse()
	: tResponse( 0 )
{
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00559449
tRepairShipsRequest::tRepairShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x005594ad
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tRepairShipsRequest* tRepairShipsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tRepairShipsRequest::~tRepairShipsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005594c9
tRepairShipsRequest::tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0055956e
tRepairShipsRequest::tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< std::string, double >& param_5 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 ),
	  m_38( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x00559625
tRepairShipsRequest::~tRepairShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055967b
void tRepairShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );

	// HYPOTHESIS: 0x0055977b writes the map here, though the symbol table types it on tInput;
	// the casts only name the symbols.
	fn_0055977b(
		reinterpret_cast<nDataStore::tInput&>( fn_0053d6fe( output << m_18, reinterpret_cast<const fn_0042b0fd_owner&>( m_28 ) ) ),
		const_cast<std::map< std::string, double >*>( &m_38 ) );
}

// FUNCTION: STARFLEETOP 0x005596b2
void tRepairShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	// MATCH-ONLY: the casts name the vector operator the original calls (0x0053d754).
	fn_005597df(
		nDataStore::operator>>( input >> m_18, *reinterpret_cast<std::vector< tMissionProfile::tMissionInfo >*>( &m_28 ) ),
		&m_38 );
}

}

// FUNCTION: STARFLEETOP 0x005596e9
int *fn_005596e9_owner::fn_005596e9()
{
	return &m_28;
}

// FUNCTION: STARFLEETOP 0x005596ed
double tRepairRates::GetRepairRate( fRepairRateIter shipID )
{
	fRepairRates.find( &shipID, shipID );
	if ( shipID.fpNode == fRepairRates.fpEnd )
	{
		throw nException::tBaseException( "shipID not found in fRepairRates", __FILE__, 137 );
	}
	return shipID.fpNode->fRate;
}
