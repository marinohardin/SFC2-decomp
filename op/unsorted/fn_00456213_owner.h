//	fn_00456213_owner.h: the class unsorted/fn_00456000.cpp defines 0x00456213 on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00456213_owner_h
#define fn_00456213_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence. 0x0051b230
// calls it on a ship's transporters, so the owner is probably tTransporterSystem.
class fn_00456213_owner
{
public:
	char fn_00456213();

	char	pad00[0x90];
	char	m_90;
};

#endif	// fn_00456213_owner_h
