//	nSwitch__tPublishUniqueName.h
//
//	Name from the exe's RTTI (.?AVtPublishUniqueName@nSwitch@@), vftable 0x007bb974. The base and
//	the members are the ones the destructor 0x00723270 destroys.
//
#if !defined( nSwitch__tPublishUniqueName_h )
#define nSwitch__tPublishUniqueName_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nSwitch
{

	class tPublishUniqueName : public nDataStore::tStreamable
	{
	public:
		tPublishUniqueName* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the handler 0x007230b0 reads both members and 0x00724000 fills them; how the
		// original reaches them is unknown.
		friend class tCentralObjectDirectory;
		friend class tProxyObjectDirectory;

		tUniqueName field_0c;
		tAddress field_3c;
	};

};

#endif
