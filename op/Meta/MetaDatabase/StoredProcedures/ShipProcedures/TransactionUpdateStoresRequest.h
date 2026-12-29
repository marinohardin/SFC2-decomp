//	TransactionUpdateStoresRequest.h
//
//	The request that buys stores for a character's ships, and its response. Only what the
//	rebuilt functions need is declared yet.
//
#if !defined( TransactionUpdateStoresRequest_h )
#define TransactionUpdateStoresRequest_h

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Common/Database/DatabaseID.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tStoresState.h"
#include "unsorted/fn_00485818_init.h"

class tShip;

// HYPOTHESIS: the owning class and its ship name map are reconstructed from this one
// function's accesses only (the map's head node sits at +0x3c of the object). The key is taken
// by reference and the name sits at +0x1c of the tree node; 0x00569c83 passes a ship's ID as the
// key, so the key is probably a tID (0x10 bytes) rather than a std::string. The class name is a
// placeholder; only fShipNames comes from the assertion.
class tShipNames
{
public:
	std::string fn_0055b087( const std::string& shipClass );

	char fPad[0x38];
	std::map< std::string, std::string > fShipNames;
};

// HYPOTHESIS: a rate table whose find helper at 0x0055973a takes the key by value; its end node
// sits at +0x64 and the function returns the address of the rate inside the found node.
// 0x00569c83 uses the address as the ship's item rates object.
struct fStoresRateNode
{
	char pad[0x20];
	double fRate;
};

struct fStoresRateTree
{
	void find( fStoresRateNode** pResult, int key );
	fStoresRateNode* end() { return fpEnd; }

	char pad[4];
	fStoresRateNode* fpEnd;
};

class tStoresItemRates
{
public:
	double* fGetRateAddress( fStoresRateNode* itRate );

	char fPad[0x60];
	fStoresRateTree fItemRates;
};

// HYPOTHESIS: a second table of the same shape; its last node sits at +0x50 and the function
// returns the address of the value inside the found node (+0x1c). 0x00569c83 copies a stores
// state from that address.
struct fStoresStateNode
{
	char pad[0x1c];
	int fValue;
};

struct fStoresStateTree
{
	void find( fStoresStateNode** pResult, int key );
	fStoresStateNode* end() { return fpEnd; }

	char pad[4];
	fStoresStateNode* fpEnd;
};

class tStoresStates
{
public:
	int* fn_0055b183( fStoresStateNode* itStores );

	char fPad[0x4c];
	fStoresStateTree fStoresStates;
};

// HYPOTHESIS: the object 0x0058b243 returns from the request; 0x005c7f7c gives the most
// missiles a ship may carry.
class c_005c7f7c
{
public:
	int fn_005c7f7c();
};

namespace nStoredProcedureArguments
{

	// RTTI names both classes. 0x00569c83 holds the request in 0xa4 bytes (built by 0x0055ac6a,
	// destroyed by 0x0055af53) and the response in 0x20 bytes, a ship vector at +0x10.
	class tTransactionUpdateStoresRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tTransactionUpdateStoresResponse : public nSwitch::tResponse
		{
		public:
			// HYPOTHESIS: the constructor (0x0055ac2b) takes the request and the updated ships.
			tTransactionUpdateStoresResponse( const tTransactionUpdateStoresRequest& request, const std::vector<tShip>& ships );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			std::vector<tShip> m_10;

			tTransactionUpdateStoresResponse();
		};

		tTransactionUpdateStoresRequest();
		// HYPOTHESIS: 0x0055ad34 (ret 0x18) and 0x0055ae3b (ret 0x20) hand their first two arguments
		// to the base constructor and copy the rest into the members in order; names not recovered.
		tTransactionUpdateStoresRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< nDatabase::tID, std::string >& param_5, const std::map< nDatabase::tID, tStoresState >& param_6 );
		tTransactionUpdateStoresRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< nDatabase::tID, std::string >& param_5, const std::map< nDatabase::tID, tStoresState >& param_6, const std::map< std::string, float >& param_7, const tCurrentTime& param_8 );
		virtual ~tTransactionUpdateStoresRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// The assertion text of 0x00569c83 names the first getter. HYPOTHESIS: the exe shares the
		// code of both getters with tRepairShipsRequest's.
		const nDatabase::tID& GetCharacterID() const;
		const std::vector<nDatabase::tID>& fn_005596e9() const;
		c_005c7f7c* fn_0058b243();

		nDatabase::tID m_18;
		std::vector<nDatabase::tID> m_28;
		// HYPOTHESIS: the name, stores and rate tables, which tShipNames, tStoresStates and
		// tStoresItemRates view. The first two are keyed by the ship's ID, as 0x00569c83 looks them
		// up. The third has the type the symbol table gives its _Init (0x00485818), although
		// 0x00569c83 finds a stores item rates object in it by ship ID.
		std::map< nDatabase::tID, std::string > m_38;
		std::map< nDatabase::tID, tStoresState > m_4c;
		std::map< std::string, float > m_60;
		tCurrentTime m_74;
	};

	// MATCH-ONLY: the exe shares the getter's code (0x0055e877) with other requests; it is called by
	// the name the symbol table has.
	inline const nDatabase::tID& tTransactionUpdateStoresRequest::GetCharacterID() const
	{
		return (const nDatabase::tID&)( (const tGetCharactersRequest*)this )->fn_0055e877();
	}
	typedef char tTransactionUpdateStoresRequest_size_is_0xa4[ sizeof( tTransactionUpdateStoresRequest ) == 0xa4 ? 1 : -1 ];

};

#endif
