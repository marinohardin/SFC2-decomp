// Unit:      Common/Database/StreamDatabaseStorage.cpp
#include "Common/Database/Database.h"

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0070bc80
void tStreamDatabaseStorage::RecoverData( tDatabase* pDatabase )
{
	for ( tObjectNode* node = field_20->_Left; node != field_20; Inc( node ) )
	{
		pDatabase->RecoverObjectFromStorage( node->field_40 );
	}
}

}
