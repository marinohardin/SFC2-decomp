//	nSwitch__tPong.h: the answer to a ping, without members of its own.

#ifndef nSwitch__tPong_h
#define nSwitch__tPong_h 1

#include "Common/DataStore/Streamable.h"

namespace nSwitch
{

	// Name and base from the exe's RTTI, vftable 0x007bb678. No destructor is declared: the handler
	// 0x00714ac0 stores no vftable before it calls the base's.
	// HYPOTHESIS: 0x00714a90 is the thunk the deleting destructor calls to destroy the object.
	class tPong : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		void fn_00714a90();
		void* scalar_deleting_destructor(unsigned char flags);
	};

}

#endif	// nSwitch__tPong_h
