//	nAsyncClientMapProcedures__tPlayerChange.h
//
//	Name from the exe's RTTI (.?AVtPlayerChange@nAsyncClientMapProcedures@@). 0x005e56ea
//	allocates 0x48 bytes for one and calls the constructor 0x005e0466.
//
#if !defined( nAsyncClientMapProcedures__tPlayerChange_h )
#define nAsyncClientMapProcedures__tPlayerChange_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures
{

	// Name from the exe's RTTI (.?AVtPlayerChange@nAsyncClientMapProcedures@@).
	class tPlayerChange : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tPlayerChange( void* relay );
		virtual ~tPlayerChange();

	protected:
		// HYPOTHESIS: only the size is known.
		void* field_44;
	};

};

typedef char nAsyncClientMapProcedures_tPlayerChange_size_is_0x48[ sizeof( nAsyncClientMapProcedures::tPlayerChange ) == 0x48 ? 1 : -1 ];

#endif
