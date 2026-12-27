//	WONAPI__BigInteger.h: the big integer of the WONAPI crypto code.
// Evidence:  the exe's name and vftable (original file unknown)

#ifndef WONAPI__BigInteger_h
#define WONAPI__BigInteger_h 1

// The vftable (0x007baffc) has three slots: two hold 0x006d1e30, the third the deleting destructor.
// HYPOTHESIS: 0x20 bytes, from the stack room its locals take; what the members are is not known.
namespace WONAPI { class BigInteger
{
public:
	BigInteger();
	BigInteger( const BigInteger& other );
	virtual void vfunction0();
	virtual void vfunction1();
	// MATCH-ONLY: throw() for 0x006ed080: the original has no unwind state around the destructor
	// call, as when the compiler has already seen its body (0x006eacb0) in the same unit.
	virtual ~BigInteger() throw();

	BigInteger fn_006ed080( const BigInteger& other ) const;
	BigInteger fn_006ed1a0( const BigInteger& other ) const;
	BigInteger fn_006ed220( const BigInteger& other ) const;
	BigInteger fn_006ed2a0( const BigInteger& other ) const;
	BigInteger fn_006ed320( const BigInteger& other ) const;

private:
	int field_4[7];
}; }

#endif	// WONAPI__BigInteger_h
