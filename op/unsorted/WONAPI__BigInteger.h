//	WONAPI__BigInteger.h: the big integer of fn_006ED000.cpp, which other classes hold.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__BigInteger_h
#define WONAPI__BigInteger_h 1

class fn_006eaa30_string;
class fn_006f1ae0_object;

// The vftable (0x007baffc) has three slots: two hold 0x006d1e30, the third the deleting destructor.
// HYPOTHESIS: 0x20 bytes, from the stack room its locals take; field_4 to field_10 are not known,
// the other members are named by offset for what 0x006ec1c0 and 0x006ec4c0 do with them.
namespace WONAPI { class BigInteger
{
public:
	BigInteger();
	BigInteger( int value );	// HYPOTHESIS: the number with that value (0x006ecf10)
	BigInteger( const BigInteger& other );
	BigInteger( int bits, fn_006f1ae0_object& source );	// HYPOTHESIS: a random number of that many bits
	explicit BigInteger( const fn_006eaa30_string& bytes );	// 0x006ecf60; HYPOTHESIS: from its bytes, the highest first
	virtual void vfunction0();
	virtual void vfunction1();
#ifdef WONAPI_BIGINTEGER_NOTHROW
	// MATCH-ONLY: throw() for 0x006ed080: the original has no unwind state around the destructor
	// call, as when the compiler has already seen its body (0x006eacb0) in the same unit.
	virtual ~BigInteger() throw();
#else
	virtual ~BigInteger();
#endif

	int fn_006ea9e0() const;	// HYPOTHESIS: the number of bytes
	BigInteger& fn_006ed020( const BigInteger& other );	// HYPOTHESIS: the assignment
	bool fn_006ed040( int bit ) const;	// HYPOTHESIS: tests a bit
	BigInteger& fn_006ed060( int bit );	// HYPOTHESIS: sets a bit
	BigInteger fn_006ed080( const BigInteger& other ) const;
	// MATCH-ONLY: throw() for 0x006efe20, as for the destructor: the original pushes an argument
	// before this call, as when the compiler knows that the function throws nothing.
	int fn_006ed100() const throw();	// HYPOTHESIS: the number of bits
	BigInteger fn_006ed110( const BigInteger& other, const BigInteger& modulus, const BigInteger& reciprocal, short bits ) const;
	BigInteger fn_006ed1a0( const BigInteger& other ) const;
	BigInteger fn_006ed220( const BigInteger& other ) const;
	BigInteger fn_006ed2a0( const BigInteger& other ) const;
	BigInteger fn_006ed320( const BigInteger& other ) const;
	int fn_006ed3a0( const BigInteger& other ) const;	// HYPOTHESIS: the comparison, 0 when equal
	BigInteger& fn_006ed3c0( short count );
	bool fn_006ed3e0( const BigInteger& other ) const;	// HYPOTHESIS: true when equal
	BigInteger fn_006ed400( int& bits ) const;
	BigInteger fn_006ed480( const BigInteger& other, const BigInteger& modulus, const BigInteger& reciprocal, short bits ) const;

	int field_4[4];
	unsigned int* field_14;		// the digits, lowest first
	unsigned short field_18;
	unsigned short field_1a;	// the number of digits in use; 0 for zero
	bool field_1c;				// true for a negative number
}; }

#endif	// WONAPI__BigInteger_h
