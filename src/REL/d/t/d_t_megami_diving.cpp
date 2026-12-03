#include "d/t/d_t_megami_diving.h"

#include "d/a/d_a_player.h"
#include "d/flag/sceneflag_manager.h"
#include "d/flag/storyflag_manager.h"
#include "f/f_base.h"

SPECIAL_ACTOR_PROFILE(MEGAMI_DIVING_TAG, dTgMegamiDiving_c, fProfile::MEGAMI_DIVING_TAG, 0x299, 0, 0);

int dTgMegamiDiving_c::create() {
    mSceneflag = mParams;
    return SUCCEEDED;
}

int dTgMegamiDiving_c::doDelete() {
    return SUCCEEDED;
}

int dTgMegamiDiving_c::actorExecute() {
    if (!mPlayerFlying) {
        dAcPy_c *player = dAcPy_c::GetLinkM();
        mPlayerFlying =
            player->CheckPlayerFly() && !player->checkActionFlags(daPlayerActBase_c::FLG0_HANGING_LEDGE);
        mStartedDive = false;
        mFallDistance = 0.0f;
    }

    if (isDiveActive()) {
        dAcPy_c *player = dAcPy_c::GetLinkM();
        player->onForceOrPreventActionFlags(0x80);
        if (!mStartedDive) {
            mStartedDive = player->getCurrentAction() == 0x13;
        }
        mFallDistance += player->mVelocity.y;
        if (mFallDistance < -500.0f && !player->CheckPlayerFly()) {
            if (player->getCurrentAction() == 0x15 && isWithinPlayerRadius(mScale.x) && mStartedDive) {
                mFallDistance = 0.0f;
                StoryflagManager::sInstance->setFlag(STORYFLAG_40);
            } else {
                mFallDistance = 0.0f;
                player->canHandleGameOver(1, 0, false);
                mPlayerFlying = false;
                if (mSceneflag < 0xFF && !SceneflagManager::sInstance->checkBoolFlag(mRoomID, mSceneflag)) {
                    SceneflagManager::sInstance->setFlag(mRoomID, mSceneflag);
                }
            }
        } else if (player->CheckPlayerFly() && mFallDistance < -500.0f) {
            player->onFlags_0x358(0x2000);
            if (mSceneflag < 0xFF && !SceneflagManager::sInstance->checkBoolFlag(mRoomID, mSceneflag)) {
                SceneflagManager::sInstance->setFlag(mRoomID, mSceneflag);
            }
        }
    }
    return SUCCEEDED;
}

int dTgMegamiDiving_c::draw() {
    return SUCCEEDED;
}

bool dTgMegamiDiving_c::isDiveActive() const {
    bool active;
    bool started;
    started = false;
    active = false;
    if (mPlayerFlying && StoryflagManager::sInstance->getCounterOrFlag(STORYFLAG_39)) {
        started = true;
    }
    if (started && !StoryflagManager::sInstance->getCounterOrFlag(STORYFLAG_40)) {
        active = true;
    }
    return active;
}
