//	unsorted/fn_00568538_object.h
//
//	The placeholder class on which unsorted/fn_00568538.cpp claims 0x00568538.
//
#if !defined( fn_00568538_object_h )
#define fn_00568538_object_h

#include <vector>
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the response nAsyncDatabaseProcedure::tKillShips keeps at +0x80
// (tKillShipsRequest::tKillShipsResponse), and this is its copy assignment.
class fn_00568538_object
{
public:
	fn_00568538_object& operator=( const fn_00568538_object& other );

	char							fField00[4];
	int								fField04;
	char							fField08;
	int								fField0c;
	std::vector< nDatabase::tID >	fField10;
};

#endif
