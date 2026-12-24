#ifndef RE_U_800F002C_H
#define RE_U_800F002C_H

/* The string pool and the path buffer of one original file (0x800F002C..0x800F201C), defined once for its per-function
   files: fn_800F002C.cpp, fn_800F080C.c, fn_800F0994.c, fn_800F0CBC.cpp, fn_800F130C.c, fn_800F15AC.cpp,
   fn_800F199C.cpp, fn_800F1C30.cpp, fn_800F1E9C.cpp and fn_800F1F88.cpp. The file picks the model and animation files of
   a character by weapon type and motion, and carries out the events of an animation (sounds, effects, lights, post
   effects, rumble). C and C++ files share this header, so it only uses the basic types: include it after the types
   header. It defines data: only files whose functions are all in that link unit may include it. */

/* The strings of the file, which the compiler pools into one object (lbl_803674B4). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Not game code (dead-stripped at link time): the strings in their original order, so that each one has its original
   offset in every file that includes this header. */
#pragma push
#pragma force_active off
#ifdef __cplusplus
extern "C"
#endif
void fe10_pool_order_800F002C(const char** p) {
    /* Names of the events of an animation (fn_80008C98 asks for one by its number), probably for a debug display. No
       function of the DOL uses these 96: the one that did is not in the link. First the two kinds that have a range of
       numbers of their own, then the single events in the order of their numbers. */
    *p++ = "\x83\x54\x83\x45\x83\x93\x83\x68\x8C\x6E";         /* 1000 and up: sounds (fn_800F14B4) */
    *p++ = "\x83\x47\x83\x74\x83\x46\x83\x4E\x83\x67\x8C\x6E"; /* 300..999: effects (fn_800F173C) */
    *p++ = "\x91\xC5\x8C\x82\x94\xAD\x90\xB6";                 /* 0: the blow lands */
    *p++ = "\x89\xF1\x94\xF0\x94\xAD\x90\xB6";                 /* 1: the blow is avoided */
    *p++ = "\x96\x82\x96\x40\x94\xAD\x90\xB6";                 /* 2: the magic starts */
    *p++ = "\x83\x8A\x83\x73\x81\x5B\x83\x67\x8A\x4A\x8E\x6E"; /* 3: repeat, start */
    *p++ = "\x83\x8A\x83\x73\x81\x5B\x83\x67\x8F\x49\x97\xB9"; /* 4: repeat, end */
    *p++ = "\x8E\x9F\x82\xC9\x90\x69\x82\xDE";                 /* 5: go on to the next motion */
    *p++ = "\x91\x4F\x82\xC9\x96\xDF\x82\xE9";                 /* 6: back to the one before */
    *p++ = "\x8A\x4A\x8E\x6E";                                 /* 7: start */
    *p++ = "\x88\xEA\x8E\x9E\x92\xE2\x8E\x7E";                 /* 8: pause */
    *p++ = "\x88\xEA\x8F\x75\x97\x68\x82\xE7\x82\xB7";         /* 9: shake the map for a moment */
    *p++ = "\x97\x68\x82\xEA\x8A\x4A\x8E\x6E";                 /* 0xA: shaking, start */
    *p++ = "\x97\x68\x82\xEA\x92\xE2\x8E\x7E";                 /* 0xB: shaking, stop */
    *p++ = "\x83\x57\x83\x83\x83\x93\x83\x76";                 /* 0xC: jump */
    *p++ = "\x92\x85\x92\x6E";                                 /* 0xD: landing */
    *p++ = "\x8E\x9D\x82\xC2";                                 /* 0xE: take hold */
    *p++ = "\x8B\xDF\x82\xC3\x82\xAD";                         /* 0xF: come near */
    *p++ = "\x97\xA3\x82\xEA\x82\xE9";                         /* 0x10: go away */
    *p++ = "\x90\xD8\x82\xE8\x91\xD6\x82\xA6";                 /* 0x11: change over */
    *p++ = "\x94\xAD\x8E\xCB";                                 /* 0x12: the shot leaves */
    *p++ = "\x93\x9E\x92\x42";                                 /* 0x13: the shot arrives */
    *p++ = "\x96\x82\x96\x40\x95\xB2\x8A\x4A\x8E\x6E";         /* 0x14: magic dust, start */
    *p++ = "\x96\x82\x96\x40\x95\xB2\x8F\x49\x97\xB9";         /* 0x15: magic dust, end */
    *p++ = "\x94\xAD\x93\xAE\x83\x47\x83\x74\x83\x46\x83\x4E\x83\x67\x8A\x4A\x8E\x6E"; /* 0x16: activation effect, start */
    *p++ = "\x96\xDA\x83\x70\x83\x60\x90\xDD\x92\xE8";         /* 0x17: blinking of the eyes */
    *p++ = "\x83\x58\x83\x4C\x83\x62\x83\x76";                 /* 0x18: skip */
    *p++ = "\x83\x41\x83\x6A\x83\x81\x8D\xC4\x90\xB6\x91\xAC\x93\x78"; /* 0x19: speed of the animation */
    *p++ = "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x90\xDD\x92\xE8"; /* 0x1A: what the camera looks at */
    /* (from here on the numbers are known only where a function asks for the event) */
    *p++ = "\x8C\x87\x94\xD4";                                 /* number not in use */
    *p++ = "30FPS\x89\xBB";                                    /* run at 30 frames per second */
    *p++ = "\x96\xDF\x82\xB7";                                 /* put back */
    *p++ = "\x83\x89\x83\x78\x83\x8B\x82\xC9\x88\xDA\x93\xAE"; /* go to a label */
    *p++ = "\x83\x89\x83\x78\x83\x8B";                         /* label */
    *p++ = "\x83\x7C\x83\x43\x83\x93\x83\x67\x83\x74\x83\x89\x83\x62\x83\x56\x83\x85"; /* 0x28: point light, flash */
    *p++ = "\x83\x7C\x83\x43\x83\x93\x83\x67\x83\x89\x83\x43\x83\x67" /* 0x29: point light, comes up */
           "\x8C\xF5\x8E\x6E\x82\xDF\x82\xE9";
    *p++ = "\x83\x7C\x83\x43\x83\x93\x83\x67\x83\x89\x83\x43\x83\x67" /* 0x2A: point light, goes down */
           "\x88\xC3\x82\xAD\x82\xC8\x82\xE9";
    *p++ = "\x89\x8C(\x92\xCA\x8F\xED)";                       /* smoke (usual) */
    *p++ = "\x89\x8C(\x92\x85\x92\x6E)";                       /* smoke (landing) */
    *p++ = "\x89\x8C(\x8E\xCE\x82\xDF)";                       /* smoke (slanting) */
    *p++ = "\x89\x8C(\x92\xBC\x90\xFC)";                       /* smoke (straight) */
    *p++ = "\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x81\x5B" /* 0x2F: the controller shakes */
           "\x82\xAA\x90\x6B\x82\xA6\x82\xE9";
    *p++ = "\x91\xAB\x89\xB9";                                 /* 0x32: a step */
    *p++ = "\x94\xF2\x82\xD1\x89\x7A\x82\xA6\x83\x57\x83\x83\x83\x93\x83\x76"; /* jump across */
    *p++ = "\x96\xDF\x82\xE8\x83\x57\x83\x83\x83\x93\x83\x76"; /* jump back */
    *p++ = "\x94\xF2\x82\xD1\x89\x7A\x82\xA6\x92\x85\x92\x6E"; /* landing of the jump across */
    *p++ = "\x96\xDF\x82\xE8\x92\x85\x92\x6E";                 /* landing of the jump back */
    *p++ = "\x8B\xE6\x90\xD8\x82\xE8";                         /* 0x37: end of a part */
    *p++ = "\x83\x74\x83\x46\x81\x5B\x83\x68\x83\x41\x83\x45\x83\x67"; /* fade out */
    *p++ = "\x83\x74\x83\x46\x81\x5B\x83\x68\x83\x43\x83\x93"; /* fade in */
    *p++ = "\x95\x90\x8A\xED\x8C\xF5\x82\xE9\x81\x69\x8F\xAC\x82\xB3\x82\xA2\x81\x6A"; /* the weapon shines (small) */
    *p++ = "\x95\x90\x8A\xED\x8C\xF5\x82\xE9\x81\x69\x91\xE5\x82\xAB\x82\xA2\x81\x6A"; /* the weapon shines (large) */
    *p++ = "\x8F\xE3\x89\xBA\x89\x9F\x82\xB5";                 /* push up and down */
    *p++ = "\x8D\xB6\x89\x45\x89\x9F\x82\xB5";                 /* push left and right */
    *p++ = "\x8F\xE3\x8F\xB8\x82\xCC\x8B\xE6\x90\xD8\x82\xE8"; /* end of the way up */
    *p++ = "\x89\xBA\x8D\x7E\x82\xCC\x8B\xE6\x90\xD8\x82\xE8"; /* end of the way down */
    *p++ = "\x8F\xE3\x95\xFB\x8C\xFC\x82\xCC\x83\x57\x83\x83\x83\x93\x83\x76\x8A\x4A\x8E\x6E"; /* jump up, start */
    *p++ = "\x8F\xE3\x95\xFB\x8C\xFC\x82\xCC\x83\x57\x83\x83\x83\x93\x83\x76\x8F\x49\x97\xB9"; /* jump up, end */
    *p++ = "\x89\xBA\x95\xFB\x8C\xFC\x82\xCC\x83\x57\x83\x83\x83\x93\x83\x76\x8A\x4A\x8E\x6E"; /* jump down, start */
    *p++ = "\x89\xBA\x95\xFB\x8C\xFC\x82\xCC\x83\x57\x83\x83\x83\x93\x83\x76\x8F\x49\x97\xB9"; /* jump down, end */
    *p++ = "\x83\x86\x83\x6A\x83\x62\x83\x67\x82\xCC\x88\xDA\x93\xAE\x8C\xC0\x8A\x45" /* limits of the unit's way, off */
           "\x89\xF0\x8F\x9C";
    *p++ = "\x83\x86\x83\x6A\x83\x62\x83\x67\x82\xCC\x88\xDA\x93\xAE\x8C\xC0\x8A\x45" /* limits of the unit's way, on */
           "\x97\x4C\x8C\xF8";
    *p++ = "\x83\x89\x83\x43\x83\x67\x95\xCF\x89\xBB";         /* 0x49: change of the light */
    *p++ = "\x93\x7C\x82\xEA\x92\x85\x92\x6E";                 /* landing of a fall */
    *p++ = "\x90\x81\x82\xC1\x94\xF2\x82\xD1\x92\x85\x92\x6E"; /* landing of a unit that was blown away */
    *p++ = "\x8B\x4F\x90\xD5\x8A\x4A\x8E\x6E";                 /* 0x50: trail of the weapon, start */
    *p++ = "\x8B\x4F\x90\xD5\x8F\x49\x97\xB9";                 /* 0x51: trail of the weapon, end */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x90\xDD\x92\xE8(Param=RGB565)"; /* colour */
    *p++ = "\x93\xA7\x96\xBE\x93\x78\x90\xDD\x92\xE8(Param=0\x81\x60" "255)"; /* transparency */
    *p++ = "\x83\x7C\x83\x58\x83\x67\x83\x47\x83\x74\x83\x46\x83\x4E\x83\x67" /* 0x96: post effects off (fn_800F199C) */
           "\x92\xE2\x8E\x7E";
    *p++ = "\x83\x75\x83\x89\x81\x5B";                         /* 0x97: blur */
    *p++ = "\x82\xDA\x82\xA9\x82\xB5";                         /* 0x98: soft */
    *p++ = "\x83\x4E\x83\x8D\x83\x58\x83\x74\x83\x46\x81\x5B\x83\x68\x91\x53\x96\xCA"; /* 0x99: cross fade, whole screen */
    *p++ = "\x83\x4F\x83\x8D\x81\x5B";                         /* 0x9A: glow */
    *p++ = "\x83\x4F\x83\x8C\x81\x5B";                         /* 0x9B: grey */
    *p++ = "\x83\x59\x81\x5B\x83\x80\x83\x43\x83\x93";         /* 0x9C: zoom in */
    *p++ = "\x83\x59\x81\x5B\x83\x80\x83\x41\x83\x45\x83\x67"; /* 0x9D: zoom out */
    *p++ = "\x94\xED\x8E\xCA\x8A\x45\x90\x5B\x93\x78\x81\x69\x89\x93\x8B\x97\x97\xA3\x81\x6A"; /* 0x9E: focus (far) */
    *p++ = "\x94\xED\x8E\xCA\x8A\x45\x90\x5B\x93\x78\x81\x69\x8B\xDF\x8B\x97\x97\xA3\x81\x6A"; /* 0x9F: focus (near) */
    *p++ = "\x90\x5B\x93\x78\x95\x60\x89\xE6";                 /* 0xA0: draw the depth */
    *p++ = "\x94\xBD\x93\x5D";                                 /* 0xA1: negative */
    *p++ = "\x94\x67";                                         /* waves */
    *p++ = "\x83\x5A\x83\x73\x83\x41";                         /* sepia */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x93\xA7\x96\xBE\x81\x6A";         /* colour (transparent) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x94\xBC\x93\xA7\x96\xBE\x81\x6A"; /* colour (half transparent) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x95\x73\x93\xA7\x96\xBE\x81\x6A"; /* colour (opaque) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x94\x92\x81\x6A"; /* colour (white) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x8D\x95\x81\x6A"; /* colour (black) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x8A\x44\x81\x6A"; /* colour (grey) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x90\xD4\x81\x6A"; /* colour (red) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x97\xCE\x81\x6A"; /* colour (green) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x90\xC2\x81\x6A"; /* colour (blue) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x89\xA9\x81\x6A"; /* colour (yellow) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x8E\x87\x81\x6A"; /* colour (purple) */
    *p++ = "\x83\x4A\x83\x89\x81\x5B\x81\x69\x90\x85\x81\x6A"; /* colour (light blue) */
    *p++ = "\x83\x47\x83\x89\x81\x5B";                         /* any other number: error */

    /* fn_800F002C, fn_800F080C and fn_800F0CBC: weapon types in the name table at lbl_804CB7C4 */
    *p++ = "\x8E\xE8\x91\x84";                 /* javelin */
    *p++ = "\x82\xC8\x82\xB5";                 /* none */
    *p++ = "OFF";
    *p++ = "\x8E\xE8\x95\x80";                 /* hand axe */
    *p++ = "\x8F\xF1";                         /* staff */
    *p++ = "\x8C\x95";                         /* sword */
    *p++ = "\x91\x84";                         /* lance */
    *p++ = "\x95\x80";                         /* axe */
    *p++ = "\x8B\x7C";                         /* bow */
    *p++ = "\x83\x7B\x83\x45\x83\x4B\x83\x93"; /* crossbow */
    *p++ = "\x91\x66\x8E\xE8";                 /* unarmed */
    /* fn_800F08DC: the same types in the names of files */
    *p++ = "sw";
    *p++ = "sp";
    *p++ = "ja";
    *p++ = "ax";
    *p++ = "ha";
    *p++ = "bw";
    *p++ = "rd";
    *p++ = "bg";
    *p++ = "ex";
    /* Models of the weapons; no function of the DOL uses these six */
    *p++ = "ironsword";
    *p++ = "ironlance";
    *p++ = "handspear";
    *p++ = "ironaxe";
    *p++ = "handaxe";
    *p++ = "ironbow";
    /* fn_800F0B08 .. fn_800F0C68: files of a character, in ymu/<name>/ */
    *p++ = "%s%s/pack.cmp";
    *p++ = "ymu/";
    *p++ = "%s%s/%s.pak";
    *p++ = "%s%s/body.gs";
    *p++ = "%s%s/skeleton.g";
    *p++ = "%s%s/%s.tpl";
    /* fn_800F0CBC: motions in the name table at lbl_804CB7C0, and the file of a motion */
    *p++ = "\x91\xD2\x8B\x40";                 /* waiting */
    *p++ = "\x91\xCC\x93\x96\x82\xBD\x82\xE8"; /* shoving */
    *p++ = "%s%s/%s_%d.ga";
    *p++ = "SND_SFX_MAYA_DATA"; /* fn_800F14B4: table of the sound events */
    *p++ = "se";                /* fn_800F15AC: joint the sounds come from */
    *p++ = "EIDTable";          /* fn_800F173C: table of the effect events */
    *p++ = "pl";                /* fn_800F1C30: joint of the point light */
}
#pragma pop
#endif

/* Path of the last file fn_800F0B08, fn_800F0BC8, fn_800F0C18, fn_800F0C68 or fn_800F0CBC was asked for */
#if !TARGET_PC
char lbl_803E8F98[0x40];
#else
extern char lbl_803E8F98[];
#endif

#endif
