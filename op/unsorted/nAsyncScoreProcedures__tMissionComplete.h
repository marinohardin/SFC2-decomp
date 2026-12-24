//	nAsyncScoreProcedures__tMissionComplete.h
//
//	Name from the exe's RTTI.
//
#if !defined( nAsyncScoreProcedures__tMissionComplete_h )
#define nAsyncScoreProcedures__tMissionComplete_h

namespace nAsyncScoreProcedures { class tMissionComplete
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tMissionComplete( void* relay );
		virtual ~tMissionComplete();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tMissionComplete* scalar_deleting_destructor( unsigned char flags );

	private:
		// HYPOTHESIS: not recovered; 0x005a30ce allocates 0x490 bytes.
		char field_04[0x490 - 4];
	};
}

#endif
