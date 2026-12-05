// HYPOTHESIS: only the virtual destructor is declared; the other virtuals and the members are
// not yet known.
class tHUDText_Base
{
public:
    virtual ~tHUDText_Base();
};

// FUNCTION: STARFLEETOP 0x0050a3b0
// FUNCTION: STARFLEETOP 0x0050a3a9
tHUDText_Base::~tHUDText_Base()
{
}
