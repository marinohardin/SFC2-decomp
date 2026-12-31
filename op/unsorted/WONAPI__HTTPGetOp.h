//	WONAPI__HTTPGetOp.h: WONAPI::HTTPGetOp, shared by fn_006E5000.cpp and fn_006E7000.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__HTTPGetOp_h
#define WONAPI__HTTPGetOp_h 1

#include <string>
#include "unsorted/fn_006e5cf0_object.h"

// Name from the exe's RTTI.
// HYPOTHESIS: the base stands for the library's own; the parameters' names.
namespace WONAPI { class HTTPGetOp : public fn_006e5cf0_object
	{
	public:
		HTTPGetOp( const std::string& host, std::string path );	// 0x006e58a0
		virtual ~HTTPGetOp();	// 0x006e5a30
		void fn_006e7d40();

		// HYPOTHESIS: an inline setter: with a plain assignment 0x006e7910 differs in registers.
		void fn_set_a4( const std::string& text )
		{
			m_a4.assign( text, 0, std::string::npos );
		}
	};
}

#endif	// WONAPI__HTTPGetOp_h
