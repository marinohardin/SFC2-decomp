// HYPOTHESIS: only the returned member's offset is known; the other members and virtuals are not.
class tOneChannelInfo
{
public:
    virtual long mGetChannelNumber();

private:
    char pad_04[0x54];
    long field_58;
};

// FUNCTION: STARFLEETOP 0x006a7920
long tOneChannelInfo::mGetChannelNumber()
{
    return field_58;
}
