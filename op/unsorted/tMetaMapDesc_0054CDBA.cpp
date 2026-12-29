//	unsorted/tMetaMapDesc_0054CDBA.cpp
//
//	The copy constructor of tMetaMapDesc, which nStoredProcedureArguments::tMetaMapDescStore's
//	constructor calls on the description it stores.

#include "unsorted/tMetaMapDesc.h"

// FUNCTION: STARFLEETOP 0x0054cdba
tMetaMapDesc::tMetaMapDesc( const tMetaMapDesc& copy )
	: nDatabase::tDatabaseObject( copy ),
	  m_48( copy.m_48 ),
	  m_4c( copy.m_4c ),
	  m_50( copy.m_50 )
{
}
