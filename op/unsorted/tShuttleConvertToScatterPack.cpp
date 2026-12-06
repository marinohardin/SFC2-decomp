// HYPOTHESIS: only the virtual destructors are declared; the other virtuals and the members
// of these two classes are not recovered yet. tShuttleConversionBase belongs in a shared
// header once one exists.
class tShuttleConversionBase
{
public:
	virtual ~tShuttleConversionBase();
};

class tShuttleConvertToScatterPack : public tShuttleConversionBase
{
public:
	virtual ~tShuttleConvertToScatterPack();
};

// FUNCTION: STARFLEETOP 0x004aa6a1
// FUNCTION: STARFLEETOP 0x004aa6bd
tShuttleConvertToScatterPack::~tShuttleConvertToScatterPack()
{
}
