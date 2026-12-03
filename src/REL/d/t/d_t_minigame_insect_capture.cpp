#include "d/t/d_t_minigame_insect_capture.h"


SPECIAL_ACTOR_PROFILE(
    TAG_MINIGAME_INSECT_CAPTURE, dTgMinigameInsectCapture_c, fProfile::TAG_MINIGAME_INSECT_CAPTURE, 0x2A6, 0, 0
);

dTgMinigameInsectCapture_c::dTgMinigameInsectCapture_c() {
    if (sInstance.get() == nullptr) {
        sInstance.link(this);
        u16 id = 0x8D;
        for (s32 i = 0; i < NUM_INSECTS; i++) {
            mInsects[i].mItemId = id++;
            mInsects[i].mCount = 0;
        }
    }
}

dTgMinigameInsectCapture_c::~dTgMinigameInsectCapture_c() {
    if (this == sInstance.get()) {
        sInstance.link(nullptr);
    }
}

int dTgMinigameInsectCapture_c::create() {
    if (this == sInstance.get()) {
        return SUCCEEDED;
    }
    return FAILED;
}

u8 dTgMinigameInsectCapture_c::getCollectedCount(s32 id) {
    s32 idx = getBugIndex(id);
    if (isValidIndex(idx)) {
        return mInsects[idx].mCount;
    }
    return 0;
}
