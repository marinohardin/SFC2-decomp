//	WONAPI__GetDirOp.h: WONAPI::GetDirOp.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__GetDirOp_h
#define WONAPI__GetDirOp_h 1

#include <list>
#include <string>
#include "unsorted/WONAPI__AsyncOpWithTracker.h"

class fn_0046de63_object;
class fn_006e87b0_object;

// Name from the exe's RTTI; 0x005d5d88 allocates 0x128 bytes. The bases between it and
// AsyncOpWithTracker (ServerRequestOp, ServerOp) are kept in the unnamed bytes.
// HYPOTHESIS: the parameter's type, and the meaning of the two members.
namespace WONAPI { class GetDirOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		GetDirOp( fn_0046de63_object* servers );	// 0x006e8e20
		// HYPOTHESIS: virtual, from its slot in the vftable; reads the reply's entries.
		virtual int fn_006e94f0();

	private:
		char field_80[ 0xdc - 0x80 ];

	public:
		unsigned long field_dc;	// flags
		std::wstring field_e0;	// the directory's path

	private:
		char field_f0[ 0x104 - 0xf0 ];

	public:
		std::list< fn_006e87b0_object* > field_104;	// the entries of the reply

	private:
		char field_110[ 0x128 - 0x110 ];
	};
}

#endif	// WONAPI__GetDirOp_h
