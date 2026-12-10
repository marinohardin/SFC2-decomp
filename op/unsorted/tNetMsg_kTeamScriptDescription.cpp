// Unit:      unsorted/tNetMsg_kTeamScriptDescription.cpp
// Functions: 0x0045b97d to 0x0045bed7, 7 in op/UNITS.tsv

// HYPOTHESIS: the member at +0x10 of the class below. It is assigned by 0x0045c707, taken to be
// its assignment operator; its class is not identified.
class fn_0045c707_object
{
public:
	void fn_0045c707( const fn_0045c707_object& other );
};

// HYPOTHESIS: the class whose assignment is 0x0045beac; no name is known. +0x00 is not assigned,
// so it is likely a vtable pointer.
class fn_0045beac_object
{
public:
	fn_0045beac_object& operator=( const fn_0045beac_object& other );

	long fField00;
	long fField04;
	bool fField08;
	long fField0c;
	fn_0045c707_object fField10;
};

// FUNCTION: STARFLEETOP 0x0045beac
fn_0045beac_object& fn_0045beac_object::operator=( const fn_0045beac_object& other )
{
	fField04 = other.fField04;
	fField08 = other.fField08;
	fField0c = other.fField0c;
	fField10.fn_0045c707( other.fField10 );
	return *this;
}
