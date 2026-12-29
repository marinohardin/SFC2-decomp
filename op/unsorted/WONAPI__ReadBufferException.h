//	WONAPI__ReadBufferException.h: shared by fn_006E1000.cpp, which throws it, and fn_006DA000.cpp.

#ifndef WONAPI__ReadBufferException_h
#define WONAPI__ReadBufferException_h 1

#include <exception>
#include <string>

// Thrown when a read passes the end of the data. Name and base from the exe's RTTI.
// HYPOTHESIS: the member's name.
namespace WONAPI { class ReadBufferException : public exception
	{
	public:
		ReadBufferException( const std::string& text ) { mText = text; }
	private:
		std::string mText;
	};
}

#endif	// WONAPI__ReadBufferException_h
