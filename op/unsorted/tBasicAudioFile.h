#ifndef UNSORTED_TBASICAUDIOFILE_H
#define UNSORTED_TBASICAUDIOFILE_H

// HYPOTHESIS: the virtual destructor (slot 0) deletes the array's items; the virtual at offset 0x94
// attaches the file to a channel (see tAudioFileInfoPart::mAttachToThisChannel). The other slots'
// names are not recovered.
class tBasicAudioFile
{
public:
    virtual ~tBasicAudioFile();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual unsigned char vfn_94(long param_1, long param_2);
    virtual long vfn_98(); // HYPOTHESIS: returns the file's sample count
    virtual long vfn_9c(); // HYPOTHESIS: returns the file's number of selections per sound
    virtual void vfn_a0();
    virtual long vfn_a4(); // HYPOTHESIS: returns the file's total size in bytes
    virtual long vfn_a8(); // HYPOTHESIS: returns the size of the file's sample data in bytes
    virtual long vfn_ac(); // HYPOTHESIS: returns the file's sample depth
    virtual long vfn_b0(); // HYPOTHESIS: returns the file's link depth
    virtual void vfn_b4();
    virtual void vfn_b8(unsigned long param_1); // HYPOTHESIS: stores the file's handle
    // HYPOTHESIS: this is the function in the slot declared above as vfn_b0, which keeps its
    // name for its callers; declared last so that the known slots keep their places.
    virtual long mGetLinkDepth();

    char field_04[0x1c];
    long field_20; // HYPOTHESIS: the link depth
};

#endif
