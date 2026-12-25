//	nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h
//
//	Name from the exe's RTTI (.?AVtUpdatePoliticalTensionMatrix@nAsyncMapProcedures@@), whose
//	base is nSwitch::tAsyncProcedure; not the database procedure of the same name in
//	nAsyncDatabaseProcedure. Vftable 0x007b419c: the scalar deleting destructor 0x005b4e67 in
//	slot 0, the other slots tAsyncProcedure's. Destructor 0x005b4e83.
//
#if !defined( nAsyncMapProcedures__tUpdatePoliticalTensionMatrix_h )
#define nAsyncMapProcedures__tUpdatePoliticalTensionMatrix_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tPoliticalTensionMatrix.h"

namespace nStoredProcedureArguments
{
	// Name from the exe's RTTI. The constructor (0x0054e3a7) is declared; the destructor the
	// procedure calls (0x0054e3fa) is implicit.
	// HYPOTHESIS: the base, as the other requests with a nested response have it.
	class tUpdatePoliticalTensionMatrixRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tUpdatePoliticalTensionMatrixResponse;

		tUpdatePoliticalTensionMatrixRequest();
		tUpdatePoliticalTensionMatrixRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tPoliticalTensionMatrix matrix );
		// The destructor is implicit (0x0054e3fa).

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tPoliticalTensionMatrix field_18;
	};
};

namespace nAsyncMapProcedures { class tUpdatePoliticalTensionMatrix; }

// Defined by its qualified name: nAsyncDatabaseProcedure declares a class of the same name.
class nAsyncMapProcedures::tUpdatePoliticalTensionMatrix : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the map controller; the map relay (0x005c1781) passes its member at +0xd4.
	tUpdatePoliticalTensionMatrix( void* ctlr );
	virtual ~tUpdatePoliticalTensionMatrix();
	// The callbacks the constructor registers for the messages 21 and 22.
	void fn_005b4ed4( const nDataStore::tBuffer* buffer );
	void fn_005b4f99( const nDataStore::tBuffer* buffer );

protected:
	// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the other
	// procedures' (its tRefCount sits at +0xc).
	tSmartPtr<tObject_005d3679> field_44;
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest field_48;
	// The name is the constructor's assertion text.
	void* fpMapCtlrS;
};

#endif
