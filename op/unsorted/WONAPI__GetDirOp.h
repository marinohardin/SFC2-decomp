//	WONAPI__GetDirOp.h: WONAPI::GetDirOp.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__GetDirOp_h
#define WONAPI__GetDirOp_h 1

#include <list>
#include <string>
#ifdef WONAPI_GETDIROP_MEMBERS	// MATCH-ONLY: for the unit of the constructor, which needs the direct base and every member
#include <set>
#define WONAPI_SERVERREQUESTOP_MEMBERS
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006e9590_tree.h"
#define WONAPI_GETDIROP_BASE WONAPI::ServerRequestOp
#else
#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#define WONAPI_GETDIROP_BASE WONAPI::AsyncOpWithTracker
#endif

class fn_0046de63_object;
class fn_006e87b0_object;

// Name from the exe's RTTI; 0x005d5d88 allocates 0x128 bytes. The bases between it and
// AsyncOpWithTracker (ServerRequestOp, ServerOp) are kept in the unnamed bytes.
// HYPOTHESIS: the parameter's type, and the meaning of the two members.
namespace WONAPI { class GetDirOp : public WONAPI_GETDIROP_BASE
	{
	public:
		GetDirOp( fn_0046de63_object* servers );	// 0x006e8e20
		virtual int fn_006e9330();	// slot 4; writes the request
		// HYPOTHESIS: virtual, from its slot in the vftable; reads the reply's entries.
		virtual int fn_006e94f0();
		virtual void fn_006e9190();	// slot 6; empties the two members the reply fills

#ifndef WONAPI_GETDIROP_MEMBERS
	private:
		char field_80[ 0xdc - 0x80 ];
#endif

	public:
		unsigned long field_dc;	// flags
		std::wstring field_e0;	// the directory's path

	private:
#ifdef WONAPI_GETDIROP_MEMBERS
		std::set< std::string > field_f0;	// HYPOTHESIS: the values are strings, as 0x006e8090 destroys them
#else
		char field_f0[ 0x104 - 0xf0 ];
#endif

	public:
		std::list< fn_006e87b0_object* > field_104;	// the entries of the reply

	private:
#ifdef WONAPI_GETDIROP_MEMBERS
		std::set< fn_006e96a0_elem > field_110;
		char field_124[ 0x128 - 0x124 ];
#else
		char field_110[ 0x128 - 0x110 ];
#endif
	};
}

#endif	// WONAPI__GetDirOp_h
