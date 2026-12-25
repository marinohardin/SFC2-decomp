#if !defined( fn_0058eab0_owner_h )
#define fn_0058eab0_owner_h

#include <map>
#include <string>
#include <vector>

#include "Common/Database/DatabaseID.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0058b4b8_owner.h"

class tShip;

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_0058eab0_owner
{
public:
	// HYPOTHESIS: the rates of a list of ships by their IDs, for repairs and for trading in.
	void fn_0058e2b1( std::vector< tShip >& ships, std::map< nDatabase::tID, double >& rates );
	void fn_0058e3fd( std::vector< tShip >& ships, std::map< nDatabase::tID, double >& rates );
	// HYPOTHESIS: the third of the same form; its map is keyed by strings.
	void fn_0058e5de( std::vector< tShip >& ships, std::map< std::string, float >& rates );
	void fn_0058ed28();
	int fn_0058eab0();
	void fn_0058ea89( int value );
	void fn_0058e9e7( const tCurrentTime& time );
	tCurrentTime fn_0058ea51();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[4];
	fn_0058b4b8_owner *	m_d0;
	char	padd4[0x14];
	tCurrentTime	m_e8;
	int	m_118;
	// HYPOTHESIS: four vectors of pointers, as in fn_0058d7fa_owner.
	fn_005717f7_vector	m_11c;
	fn_005717f7_vector	m_12c;
	fn_005717f7_vector	m_13c;
	fn_005717f7_vector	m_14c;
};

#endif
