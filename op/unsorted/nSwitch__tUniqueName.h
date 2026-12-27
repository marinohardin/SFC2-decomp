//	nSwitch__tUniqueName.h
//
//	Name from the exe's RTTI (.?AVtUniqueName@nSwitch@@), a tStreamable. The constructor is
//	0x00714da0 (no argument; it precedes the scalar deleting destructor 0x00714f10).
//	Size 0x30: nSwitch::tUniqueNameReplaced streams one at +0xc and a tAddress at +0x3c
//	(0x0072ea70), nSwitch::tDataHandler builds one at +0x7c before its member at +0xac, and
//	tNotify holds one at +0x54 before its word at +0x84.
//
#if !defined( nSwitch__tUniqueName_h )
#define nSwitch__tUniqueName_h

#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"
// MATCH-ONLY: a unit whose destructor expands ~tOptex may name another type of the same size here
// (unsorted/fn_00429a18_guard.h).
#ifndef UNIQUE_NAME_OPTEX
#define UNIQUE_NAME_OPTEX tOptex
#endif

// HYPOTHESIS: an array of characters: its address is passed to strlen.
extern const char g_00860c24[];

namespace nSwitch
{

	class tUniqueName : public nDataStore::tStreamable
	{
	public:
		tUniqueName();										// STARFLEETOP 0x00714da0
		// HYPOTHESIS: 0x00715380, which tNotify's copy constructor calls on this member.
		tUniqueName( const tUniqueName& copy );
		// HYPOTHESIS: the parameter names and the default argument: the watchdogs' constructors
		// convert a typeid to a tUniqueName, each with a string built from the same characters.
		tUniqueName( const type_info& type, const std::string& text = g_00860c24 );	// STARFLEETOP 0x00715150
		// HYPOTHESIS: the parameter names; 0x00598f0a builds a name from the log on relay's name and
		// a character's.
		tUniqueName( const std::string& name, const std::string& text );	// STARFLEETOP 0x00714f30
		virtual ~tUniqueName();
		void* scalar_deleting_destructor(unsigned char flags);

		// HYPOTHESIS: the ordering of the maps keyed by a name; 0x00715c00, by the trees that call it.
		bool operator<( const tUniqueName& compare ) const;
#ifdef UNIQUE_NAME_APPEND	// MATCH-ONLY: for the unit that defines it
		// HYPOTHESIS: appends the characters of a string to the name.
		void fn_007158e0( const char* text );
#endif

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// The destructor 0x00715750 locks and destroys the optex and frees the vector.
		// HYPOTHESIS: the members' names and the vector's element type; its elements have no
		// destructor.
		UNIQUE_NAME_OPTEX fAccess;
		std::vector<int8u> field_20;
	};

};

typedef char nSwitch_tUniqueName_size_is_0x30[ sizeof( nSwitch::tUniqueName ) == 0x30 ? 1 : -1 ];

#endif
