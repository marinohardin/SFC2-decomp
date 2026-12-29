//	unsorted/nChat__tServerInfo.h
//
//	nChat::tServerInfo, the chat server's description of itself. Its functions are in
//	unsorted/nChat__tServerInfo.cpp and unsorted/nChat__tServerInfo_005C89BE.cpp.
//
//	Name from the exe's RTTI (.?AVtServerInfo@nChat@@, derived from nDataStore::tStreamable). Its
//	vtable 0x007b45a0 holds the deleting destructor (0x005cb291), StreamOut (0x005cb32d) and
//	StreamIn (0x005cb368); the constructor is 0x005cb219, the destructor 0x005c89be.

#if !defined( nChat__tServerInfo_h )
#define nChat__tServerInfo_h

#include <string>
#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"

namespace nChat { class tServerInfo : public nDataStore::tStreamable
	{
	public:
		tServerInfo();
		// The destructor is the compiler's: 0x005c89be stores no vtable, which a written one does.

		// HYPOTHESIS: sets the members in order; no caller is written yet.
		void fn_005cb2ad( const std::string& param_1, int32 param_2, const std::string& param_3, const std::string& param_4, std::string param_5 );

		// Both stream the members in order: the string at +0x0c (the out-of-line string
		// operators 0x0042a116 and 0x0042a397), the word at +0x1c (0x00535919, 0x00535998), then
		// the strings at +0x20, +0x30 and +0x40.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: the names are not recovered; the types are the streaming operators'.
		std::string	field_0c;
		// HYPOTHESIS: written as an unsigned long and read as a long.
		int32		field_1c;
		std::string	field_20;
		std::string	field_30;
		std::string	field_40;
	};
}

// 0x50 bytes: the last string the streaming functions use ends there.
typedef char nChat_tServerInfo_size_is_0x50[ sizeof( nChat::tServerInfo ) == 0x50 ? 1 : -1 ];

#endif
