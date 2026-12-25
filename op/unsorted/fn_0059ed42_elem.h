//	fn_0059ed42_elem.h: the element of the vector at tMissionComplete's field_214.

#if !defined( fn_0059ed42_elem_h )
#define fn_0059ed42_elem_h

#include "Common/Database/DatabaseID.h"
#include <vector>

// HYPOTHESIS: the element of tMissionComplete's field_214: a character and the medal it is awarded.
struct fn_0059ed42_elem
{
	fn_0059ed42_elem( const nDatabase::tID& id, int32 medal ) : m_00( id ), m_10( medal ) {}

	nDatabase::tID m_00;
	int32 m_10;
};

#endif
