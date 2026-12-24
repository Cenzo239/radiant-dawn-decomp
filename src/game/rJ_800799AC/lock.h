#ifndef RJ_800799AC_LOCK_H
#define RJ_800799AC_LOCK_H

/* The lock class of the game: an OSMutex behind three inline virtual functions. The name table of the data files, the
 * heaps, the process system, fn_8023FC24 and the sound manager have one object each. Their static initialisers are
 * written as functions that construct the object by hand, so here the object is plain storage (LockRaw); code that calls
 * through the class table takes it as a Lock. For C and C++. */

typedef struct LockRaw LockRaw;

/* Class table */
typedef struct LockVt {
    void* rtti;               /* 0x00 no RTTI */
    int offset;               /* 0x04 */
    void (*lock)(LockRaw*);   /* 0x08 OSLockMutex */
    int (*tryLock)(LockRaw*); /* 0x0C OSTryLockMutex, not 0 if it has the mutex now */
    void (*unlock)(LockRaw*); /* 0x10 OSUnlockMutex */
} LockVt;

struct LockRaw {
    LockVt* vt;                /* 0x00 */
    unsigned char mutex[0x18]; /* 0x04 OSMutex */
};

#ifdef __cplusplus
class Lock {
public:
    virtual void lock();
    virtual int tryLock();
    virtual void unlock();
};

extern "C" {
#endif
extern LockVt lbl_80380888; /* defined with the name table, in game/rO_80065D64/fn_80076D48.cpp */
void fn_80077308(LockRaw* l);
int fn_80077310(LockRaw* l);
void fn_80077340(LockRaw* l);
#ifdef __cplusplus
}
#endif

#endif
