#include "d/t/d_t_musasabi.h"

#include "d/a/d_a_player.h"
#include "d/a/obj/d_a_obj_base.h"
#include "d/a/obj/d_a_obj_musasabi.h"
#include "f/f_base.h"
#include "f/f_profile_name.h"
#include "m/m_angle.h"
#include "m/m_vec.h"
#include "s/s_Math.h"

SPECIAL_ACTOR_PROFILE(TAG_MUSASABI, dTgMusasabi_c, fProfile::TAG_MUSASABI, 0x21C, 0, 0);

struct dTgMusasabi_HIO_c {
    /* 0x00 */ f32 mAreaHeight;
    /* 0x04 */ f32 mLoftwingSpawnHeight;
    /* 0x08 */ f32 mLoftwingAreaScale;
    /* 0x0C */ f32 mFallSpawnDistance;
    /* 0x10 */ f32 mFallSpawnHeight;
    /* 0x14 */ s16 mSpawnDelay;
};

// Not referenced by the code (only its values are), but still emitted
extern const dTgMusasabi_HIO_c sHio;
const dTgMusasabi_HIO_c sHio = {0.0f, 6000.0f, 1.0f, 1000.0f, 100.0f, 30};

int dTgMusasabi_c::create() {
    mSpawnParam = getFromParams(0, 0xF);
    if (mSpawnParam == 0xF) {
        mSpawnParam = 1;
    }
    s16 distance = getFromParams(4, 0xFFFF);
    mSpawnTimer = 30;
    mDistance = distance;
    mFallArea.set(mPosition, mRotation.y, mScale, nullptr, 0.0f);
    mVec3_c scale = mScale;
    scale.x = mScale.x * 1.0f;
    scale.y = mScale.y * 1.0f;
    scale.z = mScale.z * 1.0f;
    mLoftwingArea.set(mPosition, mRotation.y, scale, nullptr, 0.0f);
    return SUCCEEDED;
}

int dTgMusasabi_c::doDelete() {
    return SUCCEEDED;
}

int dTgMusasabi_c::actorExecute() {
    dAcPy_c *player = dAcPy_c::GetLinkM();
    mVec3_c playerPos = player->mPosition;

    if (!mSpawnedFalling) {
        if (mFallArea.checkAreaBox(playerPos) && player->getCurrentAction() == 0x13 && dAcOmusasabi_c::sCount == 0) {
            if (sLib::calcTimer(&mSpawnTimer) == 0) {
                mAng angle = player->mRotation.y;
                f32 sin = angle.sin();
                f32 cos = angle.cos();
                mVec3_c spawnPos = playerPos + mVec3_c(1000.0f * sin, 100.0f, 1000.0f * cos);
                dAcOmusasabi_c *musasabi = static_cast<dAcOmusasabi_c *>(dAcObjBase_c::create(
                    fProfile::OBJ_MUSASABI, mRoomID, (mSpawnParam & 0xF) | 0x10, &spawnPos, nullptr, nullptr, -1
                ));
                musasabi->setField_0x9AC(mDistance * 100);
                mSpawnedFalling = true;
                mSpawnTimer = 30;
            }
        } else {
            mSpawnTimer = 30;
        }
    } else if (player->getCurrentAction() != 0x7A && player->getCurrentAction() != 0x13) {
        mSpawnedFalling = false;
    }

    if (!mSpawnedLoftwing) {
        if (mLoftwingArea.checkAreaBox(playerPos) && player->getRidingActorType() == daPlayerActBase_c::RIDING_LOFTWING &&
            dAcOmusasabi_c::sCount == 0) {
            mVec3_c spawnPos = mPosition;
            spawnPos.y += 6000.0f;
            dAcObjBase_c::create(fProfile::OBJ_MUSASABI, mRoomID, 5, &spawnPos, nullptr, nullptr, -1);
            mSpawnedLoftwing = true;
        }
    } else if (!mLoftwingArea.checkAreaBox(playerPos)) {
        mSpawnedLoftwing = false;
    }

    return SUCCEEDED;
}

int dTgMusasabi_c::draw() {
    return SUCCEEDED;
}
