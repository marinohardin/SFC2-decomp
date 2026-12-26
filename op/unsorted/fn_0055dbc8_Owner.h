//	unsorted/fn_0055dbc8_Owner.h
//
//	The functions of this class are in unsorted/fn_0055DAC5.cpp.

#if !defined( fn_0055dbc8_Owner_h )
#define fn_0055dbc8_Owner_h

// HYPOTHESIS: a class whose member forwards to the member at 0x0055dc6c.
class fn_0055dc6c_Holder
{
public:
	void fn_0055dc6c( int param_1 );
};

class fn_0055dbc8_Owner
{
public:
	void fn_0055dbc8( int param_1 );
	fn_0055dc6c_Holder* fn_0055dbdb();

protected:
	char f00[0x70];
	fn_0055dc6c_Holder f70;
};

#endif
