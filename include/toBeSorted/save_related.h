#ifndef SAVE_RELATED_H
#define SAVE_RELATED_H

#include "common.h"

// Boot-time save check: waits for a request, then runs
// checkForSave -> loadSave / checkForFreeSpace -> createFiles on SaveMgr.
class SaveRelated {
public:
    SaveRelated();
    ~SaveRelated();

    static void create();
    static void remove();

    static SaveRelated *GetInstance() {
        return sInstance;
    }

    void fn_80015EA0();
    void fn_80015EC0();
    void fn_80015F40();

    bool getField_0x09() const {
        return field_0x09;
    }

private:
    void fn_80015F50();
    void fn_80015F60();
    void fn_80015F80();
    void fn_80015FD0();
    void fn_80016040();
    void fn_80016090();
    void fn_800160C0();
    void fn_80016110();
    void fn_80016140();
    void fn_80016190();
    void fn_800161B0(s32 state);
    void fn_800161C0();

    static SaveRelated *sInstance;
    static void (SaveRelated::*const sStateFuncs[])();

    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mStep;
    /* 0x08 */ u8 field_0x08;
    /* 0x09 */ bool field_0x09;
};

#endif
