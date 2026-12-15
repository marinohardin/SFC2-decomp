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

namespace nAsyncMapProcedures { class tUpdatePoliticalTensionMatrix; }

// Defined by its qualified name: nAsyncDatabaseProcedure declares a class of the same name.
class nAsyncMapProcedures::tUpdatePoliticalTensionMatrix : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tUpdatePoliticalTensionMatrix();
};

// HYPOTHESIS: the size; no member of the procedure's own is recovered.
typedef char nAsyncMapProcedures_tUpdatePoliticalTensionMatrix_size_is_0x44[ sizeof( nAsyncMapProcedures::tUpdatePoliticalTensionMatrix ) == 0x44 ? 1 : -1 ];

#endif
