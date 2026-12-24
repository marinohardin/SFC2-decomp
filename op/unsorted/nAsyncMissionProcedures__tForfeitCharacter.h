//	nAsyncMissionProcedures__tForfeitCharacter.h
//
//	Name from the exe's RTTI (.?AVtForfeitCharacter@nAsyncMissionProcedures@@), vftable 0x007b3018.
//	The constructor is 0x0057aec6; 0x005865dd allocates 0x9c bytes for one.
//
#if !defined( nAsyncMissionProcedures__tForfeitCharacter_h )
#define nAsyncMissionProcedures__tForfeitCharacter_h

#include <string>

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"

// HYPOTHESIS: member layout from the constructor and the destructor 0x0057b021.
namespace nAsyncMissionProcedures { class tForfeitCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters' types and meaning. The constructor stores the first and does
		// not read the second; 0x005865dd passes the arguments 0x00586496 passes to tTurnBreak's.
		tForfeitCharacter( void* param_1, void* param_2 );
		virtual ~tForfeitCharacter();
		// HYPOTHESIS: the callbacks for the five messages the constructor registers, 4 to 8.
		void fn_0057b07e( const nDataStore::tBuffer* buffer );
		void fn_0057b195( const nDataStore::tBuffer* buffer );
		void fn_0057b4ac( const nDataStore::tBuffer* buffer );
		void fn_0057b73c( const nDataStore::tBuffer* buffer );
		void fn_0057b8de( const nDataStore::tBuffer* buffer );
	protected:
		void* field_44;
		nStoredProcedureArguments::tForfeitEvent field_48;
		std::string field_78;
		std::string field_88;
		// HYPOTHESIS: a flag; the constructor clears the one byte.
		bool field_98;
	};
}

typedef char nAsyncMissionProcedures_tForfeitCharacter_size_is_0x9c[ sizeof( nAsyncMissionProcedures::tForfeitCharacter ) == 0x9c ? 1 : -1 ];

#endif
