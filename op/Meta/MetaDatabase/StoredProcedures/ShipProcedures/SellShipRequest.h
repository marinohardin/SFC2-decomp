#if !defined( SellShipRequest_h )
#define SellShipRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructors of the maps below
#include <map>
#include <string>

namespace nStoredProcedureArguments
{

// HYPOTHESIS: RTTI names the class and its base. nAsyncDatabaseProcedure::tTradeInShip holds
// one at +0x4c and it ends where that class's character begins (+0xc4), so it is 0x78 bytes;
// the rate tables below sit inside it (+0x3c, +0x50, +0x64).
class tSellShipRequest : public nSwitch::tRequestWithResponse
{
public:
	class tSellShipResponse;

	tSellShipRequest();
	// HYPOTHESIS: 0x00559e7f (ret 0x10) hands its first two arguments to the base constructor
	// 0x00716370 and copies the two tIDs into +0x1c and +0x2c; names not recovered.
	tSellShipRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4 );
	// HYPOTHESIS: 0x00559f6e (ret 0x1c) also copies three maps into +0x3c, +0x50 and +0x64.
	tSellShipRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4, const std::map< std::string, double >& param_5, const std::map< std::string, double >& param_6, const std::map< std::string, float >& param_7 );

	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tSellShipRequest* scalar_deleting_destructor( unsigned char flags );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// HYPOTHESIS: returns the ID of the ship to trade in; 0x0056964b compares it with the IDs
	// of the character's ships.
	const nDatabase::tID& fn_0055e613() const;

	// HYPOTHESIS: a 32-bit member: the constructor 0x00559d66 leaves it alone, 0x00559e7f and
	// 0x00559f6e set it to -1 before they copy the tIDs.
	// MATCH-ONLY: the byte view is for the functions that read it as m_18.
	union
	{
		int32 field_18;
		char m_18[4];
	};
	nDatabase::tID m_1c;
	nDatabase::tID m_2c;
	// HYPOTHESIS: three rate maps (0x0055a13a, 0x0055a18e and 0x0055a1e2 read them); the
	// constructor initializes the first two through one tree helper and the third through
	// another, so the third has other template arguments. Key and value types not recovered.
	std::map< std::string, double > m_3c;
	std::map< std::string, double > m_50;
	std::map< std::string, float > m_64;
};

typedef char nStoredProcedureArguments_tSellShipRequest_size_is_0x78[ sizeof( tSellShipRequest ) == 0x78 ? 1 : -1 ];

};

// HYPOTHESIS: the owning class and its trade-in rate map are reconstructed from this one
// function's accesses only (the map's head node sits at +0x40 of the object). The key is taken
// by reference and the rate sits at +0x20 of the tree node, which fits a 16-byte std::string key.
class tTradeInRates
{
public:
	double fGetRate( const std::string& shipClass );

	char fPad[0x3c];
	std::map< std::string, double > fTradeInRates;
};

// HYPOTHESIS: a second rate table (repair rates) with a find helper at 0x0055973a taking the key
// by value; its end node sits at +0x54 and the rate at +0x20 of a node.
struct fShipRepairRateNode
{
	char pad[0x20];
	double fRate;
};

struct fShipRepairRateTree
{
	void find( fShipRepairRateNode** pResult, int key );
	fShipRepairRateNode* end() { return fpEnd; }

	char pad[4];
	fShipRepairRateNode* fpEnd;
};

class tShipRepairRates
{
public:
	double fGetRate( fShipRepairRateNode* rate );

	char fPad[0x50];
	fShipRepairRateTree fRepairRates;
};

// HYPOTHESIS: a third rate table whose end node sits at +0x68; the function returns the address
// of the rate inside the found node (node + 0x20).
class tShipItemRates
{
public:
	double* fGetRateAddress( fShipRepairRateNode* rate );

	char fPad[0x64];
	fShipRepairRateTree fItemRates;
};

#endif
