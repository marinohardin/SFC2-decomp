//	fn_006942d0_owner.h: shared by unsorted/fn_00694000.cpp and unsorted/tStageBase.h.

#ifndef fn_006942d0_owner_h
#define fn_006942d0_owner_h 1

// HYPOTHESIS: the owner is unknown; 0x00694290 closes the entry at +0x0c, which moves the next one
// there (the shape of tPagingMechanism::mDeactivate).
class fn_006942d0_owner
{
public:
	void fn_006942d0();
	void fn_00694290( void* entry );
	bool fn_006942f0();

	char	pad00[0xc];
	void*	m_0c;
};

#endif	// fn_006942d0_owner_h
