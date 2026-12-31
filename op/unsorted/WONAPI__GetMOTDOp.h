//	WONAPI__GetMOTDOp.h: WONAPI::GetMOTDOp, shared by WonLogon.cpp, fn_006E4000.cpp and fn_006E5000.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__GetMOTDOp_h
#define WONAPI__GetMOTDOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#ifdef WONAPI_GETMOTDOP_DTOR_EXPANDED
#include "unsorted/fn_006e4ff0_text.h"
#endif

class fn_006e5350_object;

// Names from the exe's RTTI, which derives this class from AsyncOpWithTracker; 0x005d5b53 allocates
// 0xc4 bytes.
// HYPOTHESIS: the constructor's parameter; only that it is the address of an object is known.
namespace WONAPI { class GetMOTDOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		GetMOTDOp( const void* param_1 );	// 0x006e4ff0
#ifdef WONAPI_GETMOTDOP_MEMBERS	// MATCH-ONLY: the compiler's own destructor (0x006e51b0) is claimed in unsorted/fn_006E5000.cpp
		virtual ~GetMOTDOp();
#endif
		bool fn_006e5410( fn_006e5350_object* download, int index );
		void fn_006e5440();

	private:
#ifdef WONAPI_GETMOTDOP_MEMBERS	// MATCH-ONLY: for the unit of the constructor; the others keep the bytes
		// HYPOTHESIS: the members are those of fn_005d6967_object, which stands for this class.
		std::string field_80;
		bool field_90[ 2 ];
		long field_94[ 2 ];
		long field_9c[ 2 ];
		std::string field_a4[ 2 ];	// the names of the files
#elif defined( WONAPI_GETMOTDOP_DTOR_EXPANDED )	// MATCH-ONLY: for the unit of the destructor, which expands the first string's
		fn_006e4ff0_text field_80;
		bool field_90[ 2 ];
		long field_94[ 2 ];
		long field_9c[ 2 ];
		std::string field_a4[ 2 ];
#else
		char field_80[ 0xc4 - 0x80 ];
#endif
	};
}

#endif	// WONAPI__GetMOTDOp_h
