//	RepairShipsRequest.h
//
//	The request that repairs ships. Only what the rebuilt functions need is declared yet.
//
#if !defined( RepairShipsRequest_h )
#define RepairShipsRequest_h

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_004859f4_tree.h"	// the destructor of the map below
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// HYPOTHESIS: the owning class and the lookup table are not recovered; a tree
// header at +0x38/+0x3c with a find helper that takes the key by value.
struct fRepairRateNode
{
	char pad[0x20];
	double fRate;
};

struct fRepairRateIter
{
	fRepairRateIter( fRepairRateNode* p ) : fpNode( p ) {}
	operator int() const { return (int)fpNode; }
	fRepairRateNode* fpNode;
};

struct fRepairRateTree
{
	void find( fRepairRateIter* pResult, int key );
	char pad[4];
	fRepairRateNode* fpEnd;
};

// HYPOTHESIS: a view of nStoredProcedureArguments::tRepairShipsRequest; 0x00568b2e calls
// 0x005596ed on a request with no adjustment, so the table at +0x38 is the request's.
class tRepairRates
{
public:
	double GetRepairRate( fRepairRateIter shipID );
protected:
	char pad[0x38];
	fRepairRateTree fRepairRates;
};

namespace nStoredProcedureArguments
{

	// RTTI names the class. 0x00568b2e builds one with 0x00559449 and streams it in.
	class tRepairShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// The response, constructor 0x00559435.
		class tRepairShipsResponse;

		tRepairShipsRequest();
		// 0x005594c9 and 0x0055956e. The first two parameters go to the base constructor
		// 0x00716370; the others are copied into +0x18, +0x28 and +0x38.
		tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4 );
		tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< std::string, double >& param_5 );
		virtual ~tRepairShipsRequest();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tRepairShipsRequest* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// The ID of the character the ships belong to; the assertion text of 0x00568b2e names it.
		const nDatabase::tID& GetCharacterID() const;
		// HYPOTHESIS: returns the IDs of the ships to repair.
		const std::vector<nDatabase::tID>& fn_005596e9() const;

		// The character's ID and the IDs of the ships.
		nDatabase::tID m_18;
		std::vector<nDatabase::tID> m_28;
		// HYPOTHESIS: the repair rates that tRepairRates reads. The key type is not recovered:
		// 0x005596ed looks up a ship's ID, but the symbol table names the tree's initializer
		// (0x004857c8) for std::string keys, as in tSellShipRequest.
		std::map< std::string, double > m_38;
	};

	// MATCH-ONLY: the exe shares the code of both getters (0x0055e877, 0x005596e9) with other
	// classes; they are called by the names the symbol table has.
	inline const nDatabase::tID& tRepairShipsRequest::GetCharacterID() const
	{
		return (const nDatabase::tID&)( (const tGetCharactersRequest*)this )->fn_0055e877();
	}
	inline const std::vector<nDatabase::tID>& tRepairShipsRequest::fn_005596e9() const
	{
		return *(const std::vector<nDatabase::tID>*)( (fn_005596e9_owner*)this )->fn_005596e9();
	}

};

#endif
