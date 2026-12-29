//	nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate.h
//
//	Name from the exe's RTTI, vftable 0x007b3eac. The constructor is 0x005ac60b
//	(unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate_005AC60B.cpp), the destructor 0x005ac6d0.
//
#if !defined( nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate_h )
#define nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"

namespace nAsyncMapProcedures { class tGetPoliticalTensionMatrixForUpdate; }

// Defined by its qualified name: nAsyncDatabaseProcedure has a class of the same name.
class nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate : public nSwitch::tAsyncProcedure
{
public:
	tGetPoliticalTensionMatrixForUpdate();
	virtual ~tGetPoliticalTensionMatrixForUpdate();
	// The callbacks the constructor registers for the messages 20 and 21.
	void fn_005ac721( const nDataStore::tBuffer* buffer );
	void fn_005ac7bb( const nDataStore::tBuffer* buffer );

protected:
	// HYPOTHESIS: the member types follow the destructor, as in tUpdatePoliticalTensionMatrix.
	tSmartPtr<tObject_005d3679> field_44;
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest field_48;
};

#endif
