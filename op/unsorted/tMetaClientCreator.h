#ifndef tMetaClientCreator_h
#define tMetaClientCreator_h

#include <string>

namespace nSwitch {

class tUniqueName;

#ifdef CREATE_HANDLER_NAME_MEMBER
// MATCH-ONLY: for the unit that defines the constructor. It builds the name at +4 before it stores
// the vftable, as a member does; the destructor there still destroys the bytes by hand.
struct tCreateHandlerName
{
    tCreateHandlerName() { ((tUniqueName *)bytes)->tUniqueName::tUniqueName(); }
    tCreateHandlerName(const tUniqueName &name) { ((tUniqueName *)bytes)->tUniqueName::tUniqueName(name); }
    // The conversions the other bodies' casts of the member use.
    operator tUniqueName *() { return (tUniqueName *)bytes; }
    operator unsigned long() { return (unsigned long)bytes; }
    char bytes[0x30];
};
#endif

// HYPOTHESIS: only the constructor (0x0071d3f0), the virtual destructor (0x0071d450) and the size
// (0x34 bytes, from the offset of the string member that tMetaClientCreator's destructor destroys)
// are known.
class tCreateHandler {
public:
    tCreateHandler();
    // HYPOTHESIS: 0x0071d430, which tServerWatchdog's constructor calls with the name it also
    // copies into its own member.
    tCreateHandler(const tUniqueName &name);
    virtual ~tCreateHandler();
    // Slot 1 (0x0071d460) calls slot 2 and returns its result.
    virtual void *vfunction2();
    virtual void vfunction3() = 0;

#ifdef CREATE_HANDLER_NAME_MEMBER
    tCreateHandlerName m_0x04;
#else
    char m_0x04[0x30];
#endif
};

}

// HYPOTHESIS: the member at 0x34 is known from the destructor (0x00607423), the total size (0x44
// bytes) from the stack frame of the function at 0x006082ef, which holds six derived objects side
// by side, and the virtuals from the vtable at 0x007b6184: slot 0 the destructor, slot 1 a function
// every derived class inherits (0x00607460), slot 2 pure. The return type of slot 1 is a guess: one
// 32-bit value that the caller stores.
class tMetaClientCreator : public nSwitch::tCreateHandler {
public:
    // HYPOTHESIS: the default constructor is kept only because derived classes in other units still
    // declare no constructor of their own; the constructor at 0x006073af takes the string (the call
    // at 0x005f6cde passes a temporary built from a literal, and the callee pops 4 bytes).
    tMetaClientCreator();
    tMetaClientCreator(const std::string &name);
    virtual ~tMetaClientCreator();
    virtual void *vfunction2();
    virtual void vfunction3() = 0;

    std::string m_0x34;
};

#endif
