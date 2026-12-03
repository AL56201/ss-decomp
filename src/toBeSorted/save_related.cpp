#include "toBeSorted/save_related.h"

#include "d/d_s_boot.h"
#include "toBeSorted/file_manager.h"
#include "toBeSorted/save_manager.h"

SaveRelated *SaveRelated::sInstance;

SaveRelated::SaveRelated() {
    sInstance = this;
}

SaveRelated::~SaveRelated() {
    sInstance = nullptr;
}

void SaveRelated::create() {
    new SaveRelated();
    sInstance->fn_80015EA0();
}

void SaveRelated::remove() {
    if (sInstance != nullptr) {
        delete sInstance;
    }
}

void SaveRelated::fn_80015EA0() {
    mState = 0;
    field_0x08 = 0;
    field_0x09 = false;
}

void (SaveRelated::*const SaveRelated::sStateFuncs[])() = {
    &SaveRelated::fn_80015F60, &SaveRelated::fn_80015FD0, &SaveRelated::fn_80016090,
    &SaveRelated::fn_80016110, &SaveRelated::fn_80016190,
};

void SaveRelated::fn_80015EC0() {
    void (SaveRelated::*fn)() = sStateFuncs[mState];
    if (fn) {
        (this->*fn)();
    }
}

void SaveRelated::fn_80015F40() {
    field_0x08 = 1;
}

void SaveRelated::fn_80015F50() {
    fn_800161B0(0);
}

void SaveRelated::fn_80015F60() {
    if (field_0x08 == 1) {
        fn_80015F80();
    }
}

void SaveRelated::fn_80015F80() {
    if (SaveMgr::GetInstance()->checkForSave()) {
        field_0x08 = 0;
        fn_800161B0(1);
    }
}

void SaveRelated::fn_80015FD0() {
    FileManager *fileMgr = FileManager::GetInstance();
    SaveMgr *saveMgr = SaveMgr::GetInstance();
    switch (mStep) {
        case 0:
            if (saveMgr->isIdle() == true) {
                if (fileMgr->getField_0xA841() == 1) {
                    mStep = 1;
                } else {
                    mStep = 2;
                }
            }
            break;
        case 1: fn_80016040(); break;
        case 2: fn_800160C0(); break;
    }
}

void SaveRelated::fn_80016040() {
    if (SaveMgr::GetInstance()->loadSave()) {
        fn_800161B0(2);
    }
}

void SaveRelated::fn_80016090() {
    SaveMgr *saveMgr = SaveMgr::GetInstance();
    if (mStep == 0 && saveMgr->isIdle() == true) {
        fn_800161C0();
    }
}

void SaveRelated::fn_800160C0() {
    if (SaveMgr::GetInstance()->checkForFreeSpace()) {
        fn_800161B0(3);
    }
}

void SaveRelated::fn_80016110() {
    if (SaveMgr::GetInstance()->isIdle() == true) {
        if (dScBoot_c::GetInstance() != nullptr) {
            fn_800161C0();
        } else {
            fn_80016140();
        }
    }
}

void SaveRelated::fn_80016140() {
    if (SaveMgr::GetInstance()->createFiles()) {
        fn_800161B0(4);
    }
}

void SaveRelated::fn_80016190() {
    if (SaveMgr::GetInstance()->isIdle() == true) {
        fn_800161C0();
    }
}

void SaveRelated::fn_800161B0(s32 state) {
    mState = state;
    mStep = 0;
}

void SaveRelated::fn_800161C0() {
    fn_80015F50();
    field_0x09 = true;
}
