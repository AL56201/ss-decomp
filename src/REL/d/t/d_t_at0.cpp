#include "d/t/d_t_at0.h"

#include "d/a/d_a_player.h"
#include "d/d_camera.h"
#include "d/d_pad.h"
#include "d/d_sc_game.h"
#include "d/flag/sceneflag_manager.h"
#include "f/f_base.h"
#include "toBeSorted/d_camera_game.h"

SPECIAL_ACTOR_PROFILE(ATT_TAG, dTgAt0_c, fProfile::ATT_TAG, 0x28B, 0, 0);

int dTgAt0_c::create() {
    s32 cam = -1;
    if (getCameraId() != 0xFF) {
        cam = getCameraId();
    }
    mCameraId = cam;
    s32 flag = -1;
    if (getSceneflag() != 0xFF) {
        flag = getSceneflag();
    }
    mSceneflag = flag;
    mSceneflagDisables = getSceneflagEnables() != 1;
    s32 duration = getHoldDuration();
    mHoldDuration = (duration == 0x7FFF || duration < 1) ? 1 : duration;

    mArea.set(mPosition, mRotation.y, mScale, nullptr, 0.0f);
    mpPlayer = dAcPy_c::GetLinkM();
    mStartedInArea = mArea.checkAreaBox(mpPlayer->mPosition);
    field_0x140 = 0;
    mTriggered = false;
    return SUCCEEDED;
}

int dTgAt0_c::doDelete() {
    return SUCCEEDED;
}

int dTgAt0_c::actorExecute() {
    f32 threshold = 0.7f;
    if (mSceneflag != -1) {
        if ((!mSceneflagDisables && !SceneflagManager::sInstance->checkBoolFlag(mRoomID, (s32)mSceneflag)) ||
            (mSceneflagDisables && SceneflagManager::sInstance->checkBoolFlag(mRoomID, (s32)mSceneflag))) {
            return SUCCEEDED;
        }
    }

    bool inArea = mArea.checkAreaBox(mpPlayer->mPosition);
    if (mStartedInArea) {
        if (!inArea) {
            mStartedInArea = false;
        }
    } else if (inArea) {
        if (dPad::getFSStickDistance() < threshold) {
            mHoldTimer++;
            if (mHoldTimer > mHoldDuration) {
                mTriggered = true;
            }
        } else {
            mHoldTimer = 0;
        }
    } else {
        mHoldTimer = 0;
        mTriggered = false;
    }

    if (mTriggered) {
        dCamera_c *cam = dScGame_c::getCamera(0);
        if (mCameraId != -1) {
            // Same cast as in d_t_gate_to_ground
            cam->getGameCam1()->overrideCam(mCameraId, 10, (u16)mpPlayer->mRoomID, false);
        } else {
            cam->getGameCam1()->fn_800822C0(mRotation.y.degree_c());
        }
    }
    return SUCCEEDED;
}

int dTgAt0_c::draw() {
    return SUCCEEDED;
}
