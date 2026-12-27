//	tMapSettings.h: tMapSettings, the map's settings.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tMapSettings_h
#define tMapSettings_h 1

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: member names are not recovered; types and offsets follow the constructor
// and the destructor, neither of which touches the ranges kept as char arrays.
class tMapSettings
{
public:
    tMapSettings();	// 0x005c19e7
    virtual ~tMapSettings();

    tOptex m004;
    char m018[0x04];
    int m01c;
    std::vector<std::string> m020;
    fn_005717f7_vector m030;
    std::vector<std::string> m040;
    fn_005717f7_vector m050;
    std::vector<std::string> m060;
    fn_005717f7_vector m070;
    std::vector<std::string> m080;
    fn_005717f7_vector m090;
    std::vector<std::string> m0a0;
    fn_005717f7_vector m0b0;
    std::vector<std::string> m0c0;
    fn_005717f7_vector m0d0;
    std::vector<std::string> m0e0;
    fn_005717f7_vector m0f0;
    std::vector<std::string> m100;
    fn_005717f7_vector m110;
    std::vector<std::string> m120;
    fn_005717f7_vector m130;
    std::vector<std::string> m140;
    fn_005717f7_vector m150;
    std::vector<std::string> m160;
    fn_005717f7_vector m170;
    std::vector<std::string> m180;
    fn_005717f7_vector m190;
    std::vector<std::string> m1a0;
    fn_005717f7_vector m1b0;
    std::vector<std::string> m1c0;
    fn_005717f7_vector m1d0;
    std::vector<std::string> m1e0;
    fn_005717f7_vector m1f0;
    std::vector<std::string> m200;
    fn_005717f7_vector m210;
    std::vector<std::string> m220;
    fn_005717f7_vector m230;
    std::vector<std::string> m240;
    fn_005717f7_vector m250;
    std::vector<std::string> m260;
    fn_005717f7_vector m270;
    std::vector<std::string> m280;
    fn_005717f7_vector m290;
    int m2a0;
    float m2a4;
    char m2a8[0x08];
    int m2b0;
    float m2b4;
    float m2b8;
    float m2bc;
    float m2c0;
    float m2c4;
    int m2c8;
    int m2cc;
    char m2d0[0x10];
    int m2e0;
    int m2e4;
    int m2e8;
    int m2ec;
    int m2f0;
    int m2f4;
    char m2f8[0x14];
    int m30c;
    int m310;
    char m314[0x28];
    int m33c;
    int m340;
    int m344;
    float m348;
    int m34c;
    float m350;
    float m354;
    float m358;
    float m35c;
    float m360;
    std::string m364;
    std::string m374;
    std::string m384;
    std::string m394;
    std::string m3a4;
    std::string m3b4;
    std::string m3c4;
    std::string m3d4;
    std::string m3e4;
    std::string m3f4;
    std::string m404;
    std::string m414;
    std::string m424;
    std::string m434;
    std::string m444;
    std::string m454;
    std::string m464;
    std::string m474;
    float m484;
    float m488;
    int m48c;
    int m490;
    int m494;
};

#endif // tMapSettings_h
