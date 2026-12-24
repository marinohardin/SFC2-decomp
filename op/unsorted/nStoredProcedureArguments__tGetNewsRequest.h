//	nStoredProcedureArguments__tGetNewsRequest.h
//
//	Name from the exe's RTTI (.?AVtGetNewsRequest@nStoredProcedureArguments@@). Size 0x28 from
//	a local in the news flash procedure.
//
#if !defined( nStoredProcedureArguments__tGetNewsRequest_h )
#define nStoredProcedureArguments__tGetNewsRequest_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tNewsStory.h"

#include <list>

// HYPOTHESIS: the stream operators of tGetNewsResponse's list, both in unsorted/fn_0055CA3E.cpp.
// 0x0055ca3e writes the count (+0x8) and then each element's tStreamable base (+0x8 in it, after
// tAllocatedClass); 0x0055ca94 reads them back. The element type is taken as tNewsStory, the
// news database object; the original's names are not known.
nDataStore::tOutput& fn_0055ca3e( nDataStore::tOutput& output, const std::list< tNewsStory >& value );
nDataStore::tInput& fn_0055ca94( nDataStore::tInput& input, std::list< tNewsStory >& value );

// The list's destructor and the erase it calls are out of line in the original (0x0057a5be, in
// unsorted/fn_0057A000.cpp, and 0x00583342).
template<> std::list< tNewsStory >::~list();
template<> std::list< tNewsStory >::iterator std::list< tNewsStory >::erase( iterator _P );

namespace nStoredProcedureArguments { class tGetNewsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetNewsResponse;

		tGetNewsRequest();
		// HYPOTHESIS: the reply address, a request kind (2 from the news flash) and the ID
		// of the news item asked for.
		tGetNewsRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, const nDatabase::tID& id );
		virtual ~tGetNewsRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the identifier the constructor is given.
		nDatabase::tID field_18;
	};

	// Name from the exe's RTTI (.?AVtGetNewsResponse@tGetNewsRequest@nStoredProcedureArguments@@,
	// derived from nSwitch::tResponse). Vtable 0x007b2c60: the scalar deleting destructor
	// 0x005734c5, StreamOut 0x0055c915 and StreamIn 0x0055c927, which pass the list at +0x10
	// to 0x0055ca3e and 0x0055ca94. The constructor 0x00573443 calls tResponse's with 0 and
	// makes the list empty; the destructor 0x00573490 destroys the list and then tResponse,
	// storing no vtable, as VC6's implicit one does, so none is declared.
	// Defined by its qualified name: another namespace declares a class of the same name.
	class tGetNewsRequest::tGetNewsResponse : public nSwitch::tResponse
	{
	public:
		tGetNewsResponse();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::list< tNewsStory > field_10;
	};

};

// HYPOTHESIS: 0x1c bytes, tResponse's 0x10 and the list; no allocation of the class is seen.
typedef char nStoredProcedureArguments_tGetNewsRequest_tGetNewsResponse_size_is_0x1c[ sizeof( nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse ) == 0x1c ? 1 : -1 ];

#endif
