//	TransactionUpdateStoresRequest.cpp
//
//	The request that buys stores for a character's ships, and its response.
//
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructor of the map at +0x60
#include "unsorted/fn_00559047_Tree.h"
#include "unsorted/fn_0055b247_tree.h"	// the destructor of the map at +0x38
#include "unsorted/fn_0055b36d_tree.h"	// the destructor of the map at +0x4c
#include "unsorted/tMissionProfile.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include <stdlib.h>

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();
// MATCH-ONLY: the copy constructor is written out in the unit that holds its copy (0x00427bb2).
template<> std::vector<tShip>::vector( const std::vector<tShip>& _X );

// Defined in unsorted/fn_00485000.cpp.
template<> void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Init();

nDataStore::tOutput& fn_0053d6fe( nDataStore::tOutput& output, const fn_0042b0fd_owner& value );
// HYPOTHESIS: these move the maps at +0x38 and +0x4c through the stream.
nDataStore::tOutput& fn_0055bc24( nDataStore::tOutput& output, const std::map< nDatabase::tID, std::string >& value );
nDataStore::tOutput& fn_0055bc84( nDataStore::tOutput& output, const std::map< nDatabase::tID, tStoresState >& value );
nDataStore::tInput& fn_0055bce5( nDataStore::tInput& input, std::map< nDatabase::tID, std::string >& value );
nDataStore::tInput& fn_0055bd9d( nDataStore::tInput& input, std::map< nDatabase::tID, tStoresState >& value );
namespace nDataStore { template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value ); }

// MATCH-ONLY: the two maps' tree destructors, called by the names of their stand-in classes
// (0x0055b1d7 and 0x0055b20f).
template<> inline std::_Tree<nDatabase::tID, std::pair<const nDatabase::tID, std::string>, std::map<nDatabase::tID, std::string>::_Kfn, std::less<nDatabase::tID>, std::allocator<std::string> >::~_Tree()
{
	( (fn_0055b247_tree*)this )->fn_0055b1d7();
}

template<> inline std::_Tree<nDatabase::tID, std::pair<const nDatabase::tID, tStoresState>, std::map<nDatabase::tID, tStoresState>::_Kfn, std::less<nDatabase::tID>, std::allocator<tStoresState> >::~_Tree()
{
	( (fn_0055b36d_tree*)this )->fn_0055b20f();
}

// MATCH-ONLY: the library's copy of another tree's nodes for the map at +0x60, called by the
// name of its stand-in class (0x00558f64).
template<> inline void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Copy( const std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >& _X )
{
	( (fn_00559047_Tree*)this )->fn_00558f64( (const fn_00559047_Tree&)_X );
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055aba5
void fn_0055aba5() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055abb1
tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse::tTransactionUpdateStoresResponse()
	: tResponse( 0 )
{
}

}

// FUNCTION: STARFLEETOP 0x0055abda ??_GtTransactionUpdateStoresResponse@tTransactionUpdateStoresRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055abf6 ??1tTransactionUpdateStoresResponse@tTransactionUpdateStoresRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// HYPOTHESIS: the base takes one argument it does not use; the original hands it the request's
// address.
// FUNCTION: STARFLEETOP 0x0055ac2b
tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse::tTransactionUpdateStoresResponse( const tTransactionUpdateStoresRequest& request, const std::vector<tShip>& ships )
	: tResponse( reinterpret_cast<int32>( &request ) ),
	  m_10( ships )
{
}

}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055ac6a
tTransactionUpdateStoresRequest::tTransactionUpdateStoresRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055ad34
tTransactionUpdateStoresRequest::tTransactionUpdateStoresRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< nDatabase::tID, std::string >& param_5, const std::map< nDatabase::tID, tStoresState >& param_6 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 ),
	  m_38( param_5 ),
	  m_4c( param_6 )
{
}

// FUNCTION: STARFLEETOP 0x0055ae3b
tTransactionUpdateStoresRequest::tTransactionUpdateStoresRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< nDatabase::tID, std::string >& param_5, const std::map< nDatabase::tID, tStoresState >& param_6, const std::map< std::string, float >& param_7, const tCurrentTime& param_8 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 ),
	  m_38( param_5 ),
	  m_4c( param_6 ),
	  m_60( param_7 ),
	  m_74( param_8 )
{
}

// FUNCTION: STARFLEETOP 0x0055ad0e
// FUNCTION: STARFLEETOP 0x0055af53
tTransactionUpdateStoresRequest::~tTransactionUpdateStoresRequest()
{
}

// HYPOTHESIS: 0x0055a236 writes the map at +0x60, though the symbol table types it on tInput; the
// casts only name that symbol.
// FUNCTION: STARFLEETOP 0x0055afcd
void tTransactionUpdateStoresRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );

	reinterpret_cast<nDataStore::tOutput&>(
		fn_0055a236(
			reinterpret_cast<nDataStore::tInput&>(
				fn_0055bc84(
					fn_0055bc24(
						fn_0053d6fe( output << m_18, (const fn_0042b0fd_owner&)m_28 ),
						m_38 ),
					m_4c ) ),
			const_cast<std::map< std::string, float >*>( &m_60 ) ) ) << m_74;
}

// FUNCTION: STARFLEETOP 0x0055b028
void tTransactionUpdateStoresRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	fn_0055a297(
		fn_0055bd9d(
			fn_0055bce5(
				nDataStore::operator>>( input >> m_18, reinterpret_cast<std::vector< tMissionProfile::tMissionInfo >&>( m_28 ) ),
				m_38 ),
			m_4c ),
		&m_60 ) >> m_74;
}

};

// FUNCTION: STARFLEETOP 0x0055b083
unsigned char* __fastcall fn_0055b083( unsigned char* object )
{
	return object + 0x38;
}

// FUNCTION: STARFLEETOP 0x0055b087
std::string tShipNames::fn_0055b087( const std::string& shipClass )
{
	std::map< std::string, std::string >::iterator itName = fShipNames.find( shipClass );
#line 203
	validate( itName != fShipNames.end() );
	if( itName != fShipNames.end() )
	{
		return itName->second;
	}
	return "";
}
#line 179

// FUNCTION: STARFLEETOP 0x0055b12f
double* tStoresItemRates::fGetRateAddress( fStoresRateNode* itRate )
{
	fItemRates.find( &itRate, (int)itRate );
#line 221
	validate( itRate != fItemRates.end() );
	return &itRate->fRate;
}
#line 189

// FUNCTION: STARFLEETOP 0x0055b183
int* tStoresStates::fn_0055b183( fStoresStateNode* itStores )
{
	fStoresStates.find( &itStores, (int)itStores );
#line 234
	validate( itStores != fStoresStates.end() );
	return &itStores->fValue;
}
