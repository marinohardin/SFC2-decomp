#if !defined( nAsyncDatabaseProcedure__tGetNews_h )
#define nAsyncDatabaseProcedure__tGetNews_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

#include <list>
#include <vector>

class tNewsStory;

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetNews : public tAsyncDatabaseProcedure
{
public:
	tGetNews( tAsyncDatabase* pDB );
	virtual ~tGetNews();

protected:
	void fn_00573220( const nDataStore::tBuffer* pBuffer );
	// HYPOTHESIS: a member, since 0x00573220 passes this; the parameters are what it hands over:
	// the stories read, the response's list and a number from the settings.
	void fn_005734e1( std::vector< tNewsStory >* stories, std::list< tNewsStory >* result, long count );
};

}

#endif
