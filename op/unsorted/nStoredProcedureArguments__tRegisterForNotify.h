//	nStoredProcedureArguments__tRegisterForNotify.h
//
//	Name from the exe's RTTI (.?AVtRegisterForNotify@nStoredProcedureArguments@@), whose base
//	is nSwitch::tRequestWithResponse. Vftable 0x007b1e1c: the scalar deleting destructor
//	0x0055f395, StreamOut 0x0055f42c, StreamIn 0x0055f476, then the base's slots.
//	Constructors 0x0055f35a and 0x0055f3b1, destructor 0x0055f3f1.
//
#if !defined( nStoredProcedureArguments__tRegisterForNotify_h )
#define nStoredProcedureArguments__tRegisterForNotify_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tNotify.h"

namespace nStoredProcedureArguments { class tRegisterForNotify; }

	// Defined by its qualified name: nAsyncNotifyProcedures declares a class of the same name.
	class nStoredProcedureArguments::tRegisterForNotify : public nSwitch::tRequestWithResponse
	{
	public:
		class tRegisterForNotifyResponse;

		tRegisterForNotify();
		// 0x0055f3b1 (ret 4) hands its argument to tNotify's copy constructor for +0x1c.
		tRegisterForNotify( const tNotify& notify );
		virtual ~tRegisterForNotify();

		// 0x0055f42c streams the member at +0x1c through the tStreamable operator (its
		// tStreamable base at +0x24, converted with a null check), then the byte at +0x18
		// through 0x0042adc1, and calls the base's StreamOut only when that byte is set;
		// 0x0055f476 reads them in the same order and turns the byte into a bool.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		bool field_18;
		// HYPOTHESIS: the type. A class with its tStreamable base at +8, the layout of a
		// nDatabase::tDatabaseObject, as tNotify is; the class ends after it.
		tNotify field_1c;
	};

typedef char nStoredProcedureArguments_tRegisterForNotify_size_is_0xa4[ sizeof( nStoredProcedureArguments::tRegisterForNotify ) == 0xa4 ? 1 : -1 ];

#endif
