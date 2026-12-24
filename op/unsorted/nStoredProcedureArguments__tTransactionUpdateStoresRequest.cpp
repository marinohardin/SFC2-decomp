// Unit:      unsorted/nStoredProcedureArguments__tTransactionUpdateStoresRequest.cpp
// Functions: 0x0055ac6a to 0x0055b028, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructor of the map at +0x60
#include "unsorted/fn_00559047_Tree.h"

// MATCH-ONLY: the library's copy of another tree's nodes for the map at +0x60, called by the
// name of its stand-in class (0x00558f64).
template<> inline void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Copy( const std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >& _X )
{
	( (fn_00559047_Tree*)this )->fn_00558f64( (const fn_00559047_Tree&)_X );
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

};
