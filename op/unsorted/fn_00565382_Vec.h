//	fn_00565382_Vec.h: the container unsorted/fn_0056517A.cpp clears, shared with the classes that
//	hold one.

#if !defined( fn_00565382_Vec_h )
#define fn_00565382_Vec_h

#include <memory>

namespace nStoredProcedureArguments { class tRequestPostMissionTeamUpdate; }

// HYPOTHESIS: container clear of 0x54-byte elements with a virtual destructor; names are placeholders.
class fn_00565382_Elem
{
public:
	virtual ~fn_00565382_Elem();
	char pad[0x50];
};

class fn_00565382_Vec
{
public:
	// HYPOTHESIS: std::vector's default constructor, which 0x0059c810 has inline.
	explicit fn_00565382_Vec( const std::allocator< int >& al = std::allocator< int >() )
		: m0( al ), m4( 0 ), m8( 0 ), mc( 0 ) {}
	// HYPOTHESIS: 0x00565382 is this container's destructor, claimed as a plain member;
	// nAsyncScoreProcedures::tMissionComplete's destructor calls it for its member at +0xbc.
	~fn_00565382_Vec() { fn_00565382(); }
	void fn_00565382();
	// HYPOTHESIS: the vector's push_back; 0x0059e8bf gives it such a request, which has the
	// element's size.
	void fn_0059f06b( const nStoredProcedureArguments::tRequestPostMissionTeamUpdate& value );
	std::allocator< int > m0;
	fn_00565382_Elem* m4;
	fn_00565382_Elem* m8;
	fn_00565382_Elem* mc;
};

#endif
