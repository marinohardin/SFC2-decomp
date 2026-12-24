//	fn_0054695e_owner.h: the class of 0x0054695e and 0x00546986.

#if !defined( fn_0054695e_owner_h )
#define fn_0054695e_owner_h

// HYPOTHESIS: the class is unknown; its two words at +0xc and +0x10 form a sort key (0x0054695e
// orders by them, 0x00546986 compares them).
class fn_0054695e_owner
{
public:
	bool fn_0054695e( const fn_0054695e_owner* other ) const;
	int fn_00546986( const fn_0054695e_owner* other ) const;

	int field_0;
	int field_4;
	int field_8;
	int field_c;
	unsigned int field_10;
};

#endif // fn_0054695e_owner_h
