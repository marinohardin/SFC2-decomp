//	fn_0045f3d2_owner.h: the view of the campaign selector state that 0x0045f3d2 is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045f3d2_owner_h
#define fn_0045f3d2_owner_h 1

class tListBox_Select;

// HYPOTHESIS: the class is not known; it keeps two list boxes on the same selection. Only the
// members these functions use are declared.
class fn_0045f3d2_owner
{
public:
	void fn_0045f3d2( tListBox_Select *sender );
	void fn_0045f486( int index );
	void fn_0045f8bf();

	char	field_00[0x10];
	tListBox_Select *field_10;
	tListBox_Select *field_14;
	int field_18;
};

#endif	// fn_0045f3d2_owner_h
