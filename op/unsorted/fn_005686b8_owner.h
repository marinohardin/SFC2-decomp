#if !defined( fn_005686b8_owner_h )
#define fn_005686b8_owner_h

// HYPOTHESIS: a record reader keyed on a kind (fKind) and an offset (fOffset); the class is not
// known, so the members are named by their offsets.
class fn_005686b8_owner
{
public:
	int fKind;
	int m_04;
	char m_08;
	char m_09[3];
	int fOffset;
	int fn_005686b8( int base, int value );
	int fn_0056872c( int8* curState, int8 kind, unsigned int value );
	int fn_0056882f( int base, char a, char b, int value );
};

#endif
