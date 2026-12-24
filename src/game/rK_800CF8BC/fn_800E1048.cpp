#include "game/rK_800CF8BC/types.h"
#include "game/rK_800CF8BC/evcmd.h"

/* The script command registrar (names and argument counts as in commands.txt; see NOTES.md) and the reset of what the
 * commands may have left running. */
extern u8 lbl_804CB878[8];

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80366654) */
/* Scaffolding, not game code: the literals of fn_800DCF5C (fn_800D7D74.cpp) come first in the string pool of the
 * original file, so the command names start at offset 0x1B. The linker strips it (it is not force_active). */
#pragma push
#pragma force_active off
void StringPool_800E1048(const char** p) {
    p[0] = "xcam/cam";
    p[1] = ".gs";
    p[2] = ".g";
    p[3] = "xcam/%s.ga";
}
#pragma pop

extern "C" {
void fn_800C3C3C(const char*, void*, int);
void fn_8009E694(int);
void fn_8013E710();
void fn_800846BC(void*);
void fn_800EB410();
void fn_8018569C();
void fn_800E4548();
void fn_8014D310(u8*);
void fn_800D7DB0(int a);
void fn_800D7F14(int a);
void fn_800D7F98(int a);
void fn_800D805C();
void fn_800D8124();
void fn_800D81EC(int a);
void fn_800D82D0(int a);
void fn_800D83B4(int a);
#if TARGET_PC
FE10_PROTO void fn_800D8498(p32arg);
#else
void fn_800D8498(int a);
#endif
void fn_800D85C8(int a);
void fn_800D86C8(int a);
void fn_800D87C8(int a);
void fn_800D88AC(int a);
void fn_800D8990(int a);
void fn_800D8A68();
void fn_800D8B34();
void fn_800D8C00();
void fn_800D8CC8(int a);
void fn_800D8D8C(int a, int b);
void fn_800D8E00(int a, int b);
void fn_800D8E74(int a);
#if TARGET_PC
FE10_PROTO void fn_800D8F88(p32arg);
#else
void fn_800D8F88(int a);
#endif
void fn_800D90B8(int a);
void fn_800D918C(int a);
void fn_800D9258(int a);
void fn_800D9324(int a);
void fn_800D93F0(int a);
void fn_800D94BC(int a);
void fn_800D9588(int a, int b);
void fn_800D9610(int a, int b);
void fn_800D9638(int a);
void fn_800D967C(int a);
#if TARGET_PC
FE10_PROTO void fn_800D9764(int a, p32arg, p32arg);
FE10_PROTO void fn_800D97C0(int);
FE10_PROTO void fn_800D9800(int);
#else
void fn_800D9764(int a, int b, int c);
void fn_800D97C0();
void fn_800D9800();
#endif
void fn_800D9834(int a);
#if TARGET_PC
FE10_PROTO void fn_800D987C(int a, p32arg);
#else
void fn_800D987C(int a, int b);
#endif
void fn_800D9AC8(int a, int b, int c);
#if TARGET_PC
FE10_PROTO void fn_800D9CE8(int a, p32arg);
#else
void fn_800D9CE8(int a, int b);
#endif
void fn_800D9EB8(int a, int b, int c);
void fn_800D9FA8(int a, int b, int c);
void fn_800DA1FC(int a, int b, int c, int d);
void fn_800DA430(int a, int b, int c);
void fn_800DA61C(int a, int b);
void fn_800DA74C(int a, int b, int c, int d, int e);
#if TARGET_PC
FE10_PROTO void fn_800DA898(int a, p32arg);
FE10_PROTO void fn_800DA9F4(int a, p32arg);
#else
void fn_800DA898(int a, int b);
void fn_800DA9F4(int a, int b);
#endif
void fn_800DAB6C(int a, int b, int c, int d);
#if TARGET_PC
FE10_PROTO void fn_800DACF8(int a, p32arg);
#else
void fn_800DACF8(int a, int b);
#endif
void fn_800DADA0(int a, int b, int c, int d, int e);
void fn_800DAF74(int a, int b);
void fn_800DAF84(int a);
void fn_800DB0B0(int a);
void fn_800DB138(int a);
void fn_800DB214(int a);
void fn_800DB2FC(int a);
void fn_800DB3E4(int a, int b, int c);
void fn_800DB56C(int a, int b, int c);
void fn_800DB6E4(int a, int b);
void fn_800DB7B0(int a, int b);
void fn_800DB98C(int a);
void fn_800DBA10(int a);
void fn_800DBAB4(int a);
void fn_800DBB58(int a, int b);
void fn_800DBD48(int a);
void fn_800DBE1C(int a);
void fn_800DBE58();
void fn_800DBE98(void* a);
void fn_800DBEBC(void* a);
void fn_800DBEE0();
void fn_800DBF74(int a);
void fn_800DC0A8(int a);
void fn_800DC114(int a, int b, int c, int d, int e, int f);
void fn_800DC1B0(int a);
void fn_800DC204();
void fn_800DC20C(int a, int b, int c, int d);
void fn_800DC2CC(int a, int b, int c, int d);
void fn_800DC38C(int a, int b, int c);
void fn_800DC424(int a, int b, int c);
void fn_800DC5A8(int a, int b, int c);
void fn_800DC680(int a, int b, int c);
void fn_800DC770();
void fn_800DC824();
void fn_800DC9D4();
void fn_800DCAD4(int a);
void fn_800DCB34();
void fn_800DCB5C(int a, int b, int c, int d);
void fn_800DCC38(int a, int b, int c, int d);
void fn_800DCD14(int a, int b, int c, int d);
void fn_800DCDF0(int a, int b);
#if TARGET_PC
FE10_PROTO void fn_800DCEAC(int a, p32arg);
#else
void fn_800DCEAC(int a, int b);
#endif
void fn_800DCEEC(int a);
void fn_800DCF10();
void fn_800DCF34();
void fn_800DCF58();
#if TARGET_PC
FE10_PROTO void fn_800DD0F0(p32arg, int b, int c, int d);
#else
void fn_800DD0F0(int a, int b, int c, int d);
#endif
void fn_800DD1B8();
void fn_800DD20C();
void fn_800DD214(int a, int b, int c);
void fn_800DD3E4(int a, int b);
void fn_800DD4A0(int a, int b);
void fn_800DD560(int a, int b, int c);
#if TARGET_PC
FE10_PROTO void fn_800DD680(p32arg, int b);
#else
void fn_800DD680(int a, int b);
#endif
void fn_800DD7C4(int a, int b);
void fn_800DD940(int a, int b);
void fn_800DDAB8(int a, int b);
void fn_800DDC7C(int a, int b);
void fn_800DDDAC(int a, int b);
void fn_800DDE60(int a, int b);
void fn_800DDF54(int a, int b);
void fn_800DE044(int a, int b);
void fn_800DE1B8(int a, int b);
void fn_800DE324(int a, int b, int c, int d);
void fn_800DE3C0(int a, int b, int c);
void fn_800DE45C(int a, int b);
void fn_800DE4C8(int a, int b);
void fn_800DE534(int a);
void fn_800DE5FC();
void fn_800DE604(int a, int b, int c);
void fn_800DE6D8(int a, int b, int c);
void fn_800DE794(int a, int b);
#if TARGET_PC
FE10_PROTO void fn_800DE854(int a, int b, p32arg);
FE10_PROTO void fn_800DE8EC(int a, int b, p32arg);
FE10_PROTO void fn_800DE9A8(p32arg, p32arg);
#else
void fn_800DE854(int a, int b, int c);
void fn_800DE8EC(int a, int b, int c);
void fn_800DE9A8(int a, int b);
#endif
void fn_800DE9FC();
#if TARGET_PC
FE10_PROTO void fn_800DEAE8(p32arg);
FE10_PROTO void fn_800DEB88(p32arg);
#else
void fn_800DEAE8(int a);
void fn_800DEB88(int a);
#endif
void fn_800DEC18(int a, int b, int c);
void fn_800DED44(int a, int b, int c, int d);
void fn_800DEE80(int a, int b, int c, int d);
#if TARGET_PC
FE10_PROTO void fn_800DF0B8(int a, int b, int c, p32arg);
#else
void fn_800DF0B8(int a, int b, int c, int d);
#endif
void fn_800DF2C8(int a, int b);
void fn_800DF368(int a, int b);
void fn_800DF438(int a, int b);
void fn_800DF4DC(int a, int b);
void fn_800DF56C(int a, int b);
void fn_800DF5DC(int a, int b);
void fn_800DF64C(int a, int b);
void fn_800DF6C8(int a);
void fn_800DF738(int a, int b);
#if TARGET_PC
FE10_PROTO void fn_800DF7D4(p32arg);
#else
void fn_800DF7D4(int a);
#endif
void fn_800DF80C(int a);
void fn_800DF894(int a, int b, int c);
void fn_800DF940();
void fn_800DF964(int a);
void fn_800DF984(int a);
void fn_800DF9A4(int a);
void fn_800DF9C4(int a);
void fn_800DF9E4(int a, int b);
void fn_800DFA60(int a, int b);
void fn_800DFB28(int a, int b);
void fn_800DFC78(int a);
void fn_800DFCC4();
void fn_800DFD00();
void fn_800E0284(int a, int b, int c, int d, int e);
void fn_800E0394(int a, int b);
void fn_800E0468(int a);
void fn_800E052C(int a);
void fn_800E0604(int a, int b);
void fn_800E07B0(int a, int b);
void fn_800E0A40(int a, int b);
void fn_800E0C14(int a, int b, int c, int d);
void fn_800E0CDC(int a, int b, int c, int d);
void fn_800E0D78(int a, int b);
void fn_800E0E10(int a, int b);
void fn_800E0E60(int a, int b);
void fn_800E0EB0(int a);
void fn_800E0F9C(int a, int b);

/* Registers the commands with the event scripts: name, function, number of arguments. */
void fn_800E1048() {
    fn_800C3C3C("UnitFocusOff", (void*)fn_800D805C, 0);
    fn_800C3C3C("UnitFocusOn", (void*)fn_800D8124, 0);
    fn_800C3C3C("UnitFadeIn", (void*)fn_800D8A68, 0);
    fn_800C3C3C("UnitFadeOut", (void*)fn_800D8B34, 0);
    fn_800C3C3C("UnitFadeOff", (void*)fn_800D8C00, 0);
    fn_800C3C3C("UnitWalkDir", (void*)fn_800D8E74, 1);
    fn_800C3C3C("UnitMoveDir", (void*)fn_800D987C, 2);
    fn_800C3C3C("UnitMovePos", (void*)fn_800D9AC8, 3);
    fn_800C3C3C("UnitMoveRoute", (void*)fn_800D9CE8, 2);
    fn_800C3C3C("UnitSetPos", (void*)fn_800D9EB8, 3);
    fn_800C3C3C("UnitRotate", (void*)fn_800D9FA8, 3);
    fn_800C3C3C("UnitPosRotate", (void*)fn_800DA1FC, 4);
    fn_800C3C3C("UnitAngleRotate", (void*)fn_800DA430, 3);
    fn_800C3C3C("IsUnitMove", (void*)fn_800D7F98, 1);
    fn_800C3C3C("UnitMoveDelete", (void*)fn_800D7F14, 1);
    fn_800C3C3C("UnitAnimPreLoad", (void*)fn_800DACF8, 2);
    fn_800C3C3C("UnitAnim", (void*)fn_800DAF74, 2);
    fn_800C3C3C("UnitAnimEx", (void*)fn_800DADA0, 5);
    fn_800C3C3C("UnitHide", (void*)fn_800DAF84, 1);
    fn_800C3C3C("UnitShow", (void*)fn_800DB0B0, 1);
    fn_800C3C3C("UnitDead", (void*)fn_800DB138, 1);
    fn_800C3C3C("UnitRunAway", (void*)fn_800DB214, 1);
    fn_800C3C3C("UnitWarpOut", (void*)fn_800DB2FC, 1);
    fn_800C3C3C("UnitTackle", (void*)fn_800DB3E4, 3);
    fn_800C3C3C("UnitPush", (void*)fn_800DB56C, 3);
    fn_800C3C3C("UnitTransform", (void*)fn_800DB7B0, 2);
    fn_800C3C3C("InstantUnitTransform", (void*)fn_800DB6E4, 2);
    fn_800C3C3C("_dispos", (void*)fn_800D9588, 2);
    fn_800C3C3C("_idispos", (void*)fn_800D9610, 2);
    fn_800C3C3C("IsDispos", (void*)fn_800D97C0, 0);
    fn_800C3C3C("DisposGetCount", (void*)fn_800D9800, 0);
    fn_800C3C3C("DisposGetUnit", (void*)fn_800D9834, 1);
    fn_800C3C3C("DisposGetRankGroup", (void*)fn_800D9638, 1);
    fn_800C3C3C("DisposGetGroupCenter", (void*)fn_800D9764, 3);
    fn_800C3C3C("DisposAuxiliary", (void*)fn_800D967C, 1);
    fn_800C3C3C("MapLoad", (void*)fn_800DBE1C, 1);
    fn_800C3C3C("MapFree", (void*)fn_800DBE58, 0);
    fn_800C3C3C("MapReload", (void*)fn_800DBEE0, 0);
    fn_800C3C3C("DisposLoad", (void*)fn_800DBE98, 1);
    fn_800C3C3C("DisposFree", (void*)fn_800DBEBC, 1);
    fn_800C3C3C("InstantDoorOpen", (void*)fn_800DD7C4, 2);
    fn_800C3C3C("InstantDoorClose", (void*)fn_800DD940, 2);
    fn_800C3C3C("DoorOpen", (void*)fn_800DDAB8, 2);
    fn_800C3C3C("DoorClose", (void*)fn_800DDC7C, 2);
    fn_800C3C3C("InstantRoofOpen", (void*)fn_800DDE60, 2);
    fn_800C3C3C("InstantRoofClose", (void*)fn_800DDF54, 2);
    fn_800C3C3C("RoofOpen", (void*)fn_800DE044, 2);
    fn_800C3C3C("RoofClose", (void*)fn_800DE1B8, 2);
    fn_800C3C3C("TBoxOpen", (void*)fn_800DDDAC, 2);
    fn_800C3C3C("VisitIn", (void*)fn_800DE5FC, 3);
    fn_800C3C3C("VisitOut", (void*)fn_800DE604, 3);
    fn_800C3C3C("BuildDestruction", (void*)fn_800DE794, 2);
    fn_800C3C3C("SetTerrName", (void*)fn_800DE854, 3);
    fn_800C3C3C("SetTerrData", (void*)fn_800DE8EC, 3);
    fn_800C3C3C("SetOutLink", (void*)fn_800DBF74, 1);
    fn_800C3C3C("SetSight", (void*)fn_800DC0A8, 1);
    fn_800C3C3C("SetWeather", (void*)fn_800DC1B0, 1);
    fn_800C3C3C("GetWeather", (void*)fn_800DC204, 0);
    fn_800C3C3C("SetWeatherAlpha", (void*)fn_800DC38C, 3);
    fn_800C3C3C("SetAmbient", (void*)fn_800DC20C, 4);
    fn_800C3C3C("SetDiffuse", (void*)fn_800DC2CC, 4);
    fn_800C3C3C("SetFog", (void*)fn_800DC114, 6);
    fn_800C3C3C("SetGrid", (void*)fn_800D90B8, 1);
    fn_800C3C3C("SetCircle", (void*)fn_800D918C, 1);
    fn_800C3C3C("SetUnitIcon", (void*)fn_800D9258, 1);
    fn_800C3C3C("SetUnitGauge", (void*)fn_800D9324, 1);
    fn_800C3C3C("SetUnitMask", (void*)fn_800D93F0, 1);
    fn_800C3C3C("SetUnitAlways", (void*)fn_800D94BC, 1);
    fn_800C3C3C("SetEventBattle", (void*)fn_800D7DB0, 1);
    fn_800C3C3C("SetLisner", (void*)fn_800DC424, 3);
    fn_800C3C3C("SetMapCamera", (void*)fn_800DC5A8, 3);
    fn_800C3C3C("InstantSetMapCamera", (void*)fn_800DC680, 3);
    fn_800C3C3C("CopyMapCamera", (void*)fn_800DC770, 0);
    fn_800C3C3C("PastMapCamera", (void*)fn_800DC824, 0);
    fn_800C3C3C("InstantPastMapCamera", (void*)fn_800DC9D4, 0);
    fn_800C3C3C("SetMapCameraWeight", (void*)fn_800DCAD4, 1);
    fn_800C3C3C("CreateEventCamera", (void*)fn_800DCB34, 0);
    fn_800C3C3C("SetEventCameraAt", (void*)fn_800DCB5C, 4);
    fn_800C3C3C("SetEventCameraEye", (void*)fn_800DCC38, 4);
    fn_800C3C3C("SetEventCameraRot", (void*)fn_800DCD14, 4);
    fn_800C3C3C("SetEventCameraUnit", (void*)fn_800DCDF0, 2);
    fn_800C3C3C("SetEventCameraCurve", (void*)fn_800DCEAC, 2);
    fn_800C3C3C("StartEventCamera", (void*)fn_800DCEEC, 1);
    fn_800C3C3C("ClearEventCamera", (void*)fn_800DCF10, 0);
    fn_800C3C3C("DeleteEventCamera", (void*)fn_800DCF34, 0);
    fn_800C3C3C("IsEventCamera", (void*)fn_800DCF58, 0);
    fn_800C3C3C("SetEventCameraPrec", (void*)fn_800D8CC8, 1);
    fn_800C3C3C("ShowMapCursor", (void*)fn_800DE9A8, 2);
    fn_800C3C3C("HideMapCursor", (void*)fn_800DE9FC, 0);
    fn_800C3C3C("EffectPlay", (void*)fn_800DEAE8, 1);
    fn_800C3C3C("EffectPlay2D", (void*)fn_800DEB88, 1);
    fn_800C3C3C("EffectPos", (void*)fn_800DEC18, 3);
    fn_800C3C3C("EffectXYZ", (void*)fn_800DED44, 4);
    fn_800C3C3C("EffectRotate", (void*)fn_800DEE80, 4);
    fn_800C3C3C("EffectUnit", (void*)fn_800DF0B8, 4);
    fn_800C3C3C("EffectCamera", (void*)fn_800DF2C8, 2);
    fn_800C3C3C("EffectScale", (void*)fn_800DF4DC, 2);
    fn_800C3C3C("EffectSpeed", (void*)fn_800DF56C, 2);
    fn_800C3C3C("EffectDepth", (void*)fn_800DF5DC, 2);
    fn_800C3C3C("EffectPriority", (void*)fn_800DF64C, 2);
    fn_800C3C3C("EffectLoop", (void*)fn_800DF368, 2);
    fn_800C3C3C("EffectCycle", (void*)fn_800DF438, 2);
    fn_800C3C3C("EffectDelete", (void*)fn_800DF6C8, 1);
    fn_800C3C3C("EffectFadeOut", (void*)fn_800DF738, 2);
    fn_800C3C3C("EffectPreLoad", (void*)fn_800DF7D4, 1);
    fn_800C3C3C("IsEffect", (void*)fn_800DF80C, 1);
    fn_800C3C3C("FileCameraPlay", (void*)fn_800DD0F0, 4);
    fn_800C3C3C("IsFileCamera", (void*)fn_800DD1B8, 0);
    fn_800C3C3C("SetCameraDisp", (void*)fn_800DD20C, 1);
    fn_800C3C3C("MapHide", (void*)fn_800E0468, 1);
    fn_800C3C3C("MapShow", (void*)fn_800E052C, 1);
    fn_800C3C3C("EventQuake", (void*)fn_800DF894, 3);
    fn_800C3C3C("EventQuakeStop", (void*)fn_800DF940, 0);
    fn_800C3C3C("BuildInstShow", (void*)fn_800DD3E4, 2);
    fn_800C3C3C("BuildInstHide", (void*)fn_800DD4A0, 2);
    fn_800C3C3C("BuildInstReject", (void*)fn_800DD560, 3);
    fn_800C3C3C("BuildInstRejectByName", (void*)fn_800DD680, 2);
    fn_800C3C3C("BuildInstAnim", (void*)fn_800DD214, 3);
    fn_800C3C3C("SetRoofEnable", (void*)fn_800DE6D8, 3);
    fn_800C3C3C("BuildInstTorch", (void*)fn_800DE324, 4);
    fn_800C3C3C("BuildInstExtinction", (void*)fn_800DE3C0, 3);
    fn_800C3C3C("BuildInstGetX", (void*)fn_800DE45C, 2);
    fn_800C3C3C("BuildInstGetY", (void*)fn_800DE4C8, 2);
    fn_800C3C3C("SetMapLamp", (void*)fn_800DE534, 1);
    fn_800C3C3C("GetMapHeightBase", (void*)fn_800D8D8C, 2);
    fn_800C3C3C("GetMapHeight", (void*)fn_800D8E00, 2);
    fn_800C3C3C("SetPullCursor", (void*)fn_800DF964, 1);
    fn_800C3C3C("SetCamSuspend", (void*)fn_800DF984, 1);
    fn_800C3C3C("SetCamHold", (void*)fn_800DF9A4, 1);
    fn_800C3C3C("SetOnBtFocus", (void*)fn_800DF9C4, 1);
    fn_800C3C3C("UnitSetFixed", (void*)fn_800DF9E4, 2);
    fn_800C3C3C("UnitSetScale", (void*)fn_800DA61C, 2);
    fn_800C3C3C("UnitSetColor", (void*)fn_800DA74C, 5);
    fn_800C3C3C("UnitSetAnim", (void*)fn_800DA898, 2);
    fn_800C3C3C("UnitSetAID", (void*)fn_800DA9F4, 2);
    fn_800C3C3C("UnitSetOffset", (void*)fn_800DAB6C, 4);
    fn_800C3C3C("UnitWalkHold", (void*)fn_800D82D0, 1);
    fn_800C3C3C("UnitWalkPush", (void*)fn_800D81EC, 1);
    fn_800C3C3C("UnitWalkReverse", (void*)fn_800D83B4, 1);
    fn_800C3C3C("UnitWalkAnim", (void*)fn_800D8498, 1);
    fn_800C3C3C("UnitWalkTime", (void*)fn_800D85C8, 1);
    fn_800C3C3C("UnitWalkSpeed", (void*)fn_800D86C8, 1);
    fn_800C3C3C("UnitWaitAnim", (void*)fn_800D8F88, 1);
    fn_800C3C3C("UnitWalkGround", (void*)fn_800D87C8, 1);
    fn_800C3C3C("UnitWalkManual", (void*)fn_800D88AC, 1);
    fn_800C3C3C("UnitRotateAnim", (void*)fn_800D8990, 1);
    fn_800C3C3C("UnitSetScaleAll", (void*)fn_800DBD48, 1);
    fn_800C3C3C("UnitLooksChange", (void*)fn_800DFA60, 2);
    fn_800C3C3C("UnitSetHand", (void*)fn_800DFB28, 2);
    fn_800C3C3C("HidePrim2D", (void*)fn_800DFC78, 1);
    fn_800C3C3C("GetFukiPosX", (void*)fn_800DFCC4, 0);
    fn_800C3C3C("GetFukiPosY", (void*)fn_800DFD00, 0);
    fn_800C3C3C("ShowPoint", (void*)fn_800E0284, 5);
    fn_800C3C3C("HidePoint", (void*)fn_800E0394, 2);
    fn_800C3C3C("UnitRescue", (void*)fn_800E0604, 2);
    fn_800C3C3C("UnitDropOff", (void*)fn_800E07B0, 2);
    fn_800C3C3C("UnitChildSend", (void*)fn_800E0A40, 2);
    fn_800C3C3C("UnitGetDir", (void*)fn_800DB98C, 1);
    fn_800C3C3C("UnitReplace", (void*)fn_800DBB58, 2);
    fn_800C3C3C("UnitGetStrike", (void*)fn_800DBA10, 1);
    fn_800C3C3C("UnitGetFumble", (void*)fn_800DBAB4, 1);
    fn_800C3C3C("PostEffectStart", (void*)fn_800E0C14, 4);
    fn_800C3C3C("PostEffectColor", (void*)fn_800E0CDC, 4);
    fn_800C3C3C("PostEffectStop", (void*)fn_800E0D78, 2);
    fn_800C3C3C("GetFragileHP", (void*)fn_800E0E10, 2);
    fn_800C3C3C("GetFragileMaxHP", (void*)fn_800E0E60, 2);
    fn_800C3C3C("SetTimeScale", (void*)fn_800E0EB0, 1);
    fn_800C3C3C("ShowHealWindow", (void*)fn_800E0F9C, 2);
}

void fn_800E1D94() {
    fn_8009E694(0);
    fn_8013E710();
    fn_800846BC(lbl_80384030);
    fn_800EB410();
    fn_8018569C();
    fn_800E4548();
    fn_8014D310(lbl_804CB878);
}
}
