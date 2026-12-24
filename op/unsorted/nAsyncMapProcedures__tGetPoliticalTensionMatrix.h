//	nAsyncMapProcedures__tGetPoliticalTensionMatrix.h
//
//	Name from the exe's RTTI, vftable 0x007b3e80. The constructor is 0x005ac452; scalar deleting
//	destructor 0x005ac4ba, destructor 0x005ac4d6.
//
#if !defined( nAsyncMapProcedures__tGetPoliticalTensionMatrix_h )
#define nAsyncMapProcedures__tGetPoliticalTensionMatrix_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetPoliticalTensionMatrix : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tGetPoliticalTensionMatrix( void* relay );
		virtual ~tGetPoliticalTensionMatrix();
		// HYPOTHESIS: the callback for the message the constructor registers, 19.
		void fn_005ac4e1( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
