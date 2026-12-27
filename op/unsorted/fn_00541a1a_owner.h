//	fn_00541a1a_owner.h: the owner of 0x00541a1a, shared with the unit that calls it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00541a1a_owner_h
#define fn_00541a1a_owner_h 1

// HYPOTHESIS: the owning class is not known; only the float at +0x48 is read. 0x005ff35b calls it on
// an element of a vector of tServCharacter::tShipCache.
class fn_00541a1a_owner
{
public:
	float fn_00541a1a() const;

	char	pad_00[0x48];
	float	field_48;
};

#endif	// fn_00541a1a_owner_h
