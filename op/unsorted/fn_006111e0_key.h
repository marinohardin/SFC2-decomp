//	fn_006111e0_key.h: a record's id as the key of a map's lookup, for 0x006111e0 and 0x00615520.

#ifndef fn_006111e0_key_h
#define fn_006111e0_key_h 1

// MATCH-ONLY: a record's id, read through a conversion to a reference. The conversion leaves no
// code, but with it VC6 gives the registers of the map's lookup out as the original has them; a
// plain read or getter of the id does not.
struct fn_006111e0_key
{
	operator const long&() const { return id; }

	long	id;
};

#endif	// fn_006111e0_key_h
