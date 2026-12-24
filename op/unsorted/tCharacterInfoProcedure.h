//	tCharacterInfoProcedure.h
//
#if !defined( tCharacterInfoProcedure_h )
#define tCharacterInfoProcedure_h

#include "Switch/AsyncProcedure.h"

class tMetaClientPlayerListPanel;

class tCharacterInfoProcedure : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the callback for a client character message.
	void fn_00601ca9( const nDataStore::tBuffer* buffer );

protected:
	tMetaClientPlayerListPanel* field_44;
};

#endif
