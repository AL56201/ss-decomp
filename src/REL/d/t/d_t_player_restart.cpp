#include "d/t/d_t_player_restart.h"

#include "d/a/d_a_player.h"
#include "d/d_bzs_types.h"
#include "d/d_room.h"
#include "d/d_stage.h"
#include "d/flag/sceneflag_manager.h"
#include "f/f_base.h"
#include "toBeSorted/event_manager.h"
#include "toBeSorted/file_manager.h"

SPECIAL_ACTOR_PROFILE(PL_RESTART, dTgPlayerRestart_c, fProfile::PL_RESTART, 0x291, 0, 0);

int dTgPlayerRestart_c::create() {
    mArea.set(mPosition, mRotation.y, mScale, nullptr, 0.0f);

    mRespawnRoom = getFromParams(12, 0x3F);
    if (mRespawnRoom >= 0x3F) {
        mRespawnRoom = mRoomID;
    }

    if (getFromParams(18, 0x3) == 1) {
        onFlag(FLAG_0x1);
    }

    int type = getFromParams(20, 0x3);
    if (type == 1) {
        onFlag(FLAG_SET_FILE_B);
        mActorProperties |= AC_PROP_0x4;
    } else if (type == 2) {
        onFlag(FLAG_GAME_OVER | FLAG_0x20);
    } else if (getFromParams(22, 0x3) == 1) {
        onFlag(FLAG_0x20);
    }

    mEnableSceneflag = mRotation.z & 0xFF;
    mDisableSceneflag = (mRotation.z >> 8) & 0xFF;
    mRotation.z = 0;
    mPriority = getFromParams(8, 0xF);

    return SUCCEEDED;
}

int dTgPlayerRestart_c::actorExecute() {
    if (!checkFlag(FLAG_ENTRANCE_READ)) {
        onFlag(FLAG_ENTRANCE_READ);
        dRoom_c *room = dStage_c::GetInstance()->getRoom(mRespawnRoom);
        if (room == nullptr) {
            deleteRequest();
            return SUCCEEDED;
        }
        const PLY *entrance = room->getEntranceById(getFromParams(0, 0xFF));
        mRespawnPos = entrance->position;
        mRespawnAngle = entrance->angle.y;
    }

    dAcPy_c *player = dAcPy_c::GetLink2();
    if (!SceneflagManager::sInstance->checkBoolFlag(mRoomID, mDisableSceneflag) &&
        (mEnableSceneflag >= 0xFF || SceneflagManager::sInstance->checkBoolFlag(mRoomID, mEnableSceneflag)) &&
        mArea.checkAreaBox(player->mPosition)) {
        if (checkFlag(FLAG_SET_FILE_B)) {
            if (!checkFlag(FLAG_FILE_B_SET) && FileManager::GetInstance()->getCurrentHealth() != 0 &&
                !EventManager::isInEvent()) {
                onFlag(FLAG_FILE_B_SET);
                FileManager::GetInstance()->setInfo_FileB(getFromParams(0, 0xFF), mRespawnRoom);
                mArea.set(mPosition, mRotation.y, mScale, nullptr, 50.0f);
            }
            if (checkFlag(FLAG_FILE_B_SET)) {
                player->onForceOrPreventActionFlags(0x2000000);
            }
        } else if (player->setVoidoutRespawnPos(
                       mRespawnPos, mRespawnAngle, mRespawnRoom, mPriority, checkFlag(FLAG_0x1), checkFlag(FLAG_0x20)
                   ) &&
                   checkFlag(FLAG_GAME_OVER)) {
            player->canHandleGameOver(1, 0, false);
            player->onForceOrPreventActionFlags(0x80);
        }
    } else if (checkFlag(FLAG_FILE_B_SET)) {
        offFlag(FLAG_FILE_B_SET);
        mArea.set(mPosition, mRotation.y, mScale, nullptr, 0.0f);
    }

    return SUCCEEDED;
}
