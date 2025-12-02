/*
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "player.h"
#include "media_log.h"
#include "player_err_code.h"

#include "mpp_dec_type.h"
#include "mpp_list.h"
#include "mpp_log.h"
#include "mpp_mem.h"
#include "mpp_fb.h"
#include "aic_message.h"
#include "aic_player.h"
#include "aic_core.h"
// #include "pms_interface.h"

using namespace std;

typedef struct {
    std::string uri;
    struct aic_player *player;
    rt_device_t renderDev;
    struct aicfb_alpha_config alpha_bak;
    std::shared_ptr<class PlayerCallback> cb;
} Playctx;

static Playctx *g_playerCtx = NULL;
static int g_renderPower = 0;

namespace OHOS {
namespace Media {
class Player;

Player::Player()
{
    MEDIA_INFO_LOG("Player process");
    // player_ = PlayerClient::GetInstance();
    if (g_playerCtx != NULL) {
        MEDIA_ERR_LOG("only support one player");
        return;
    }
    g_playerCtx = (Playctx *)malloc(sizeof(Playctx));
    if (g_playerCtx == NULL) {
        MEDIA_ERR_LOG("init ctx err");
        return;
    }
    (void)memset(g_playerCtx, 0, sizeof(*g_playerCtx));
}

Player::~Player()
{
    MEDIA_INFO_LOG("~Player process");
    if (g_playerCtx != NULL) {
        free(g_playerCtx);
        g_playerCtx = NULL;
    }
}

int32_t Player::SetSource(const Source &source)
{
    MEDIA_INFO_LOG("process in");
    if (g_playerCtx == NULL) {
        return PLAYER_INIT_ERR;
    }
    g_playerCtx->uri = source.GetSourceUri();
    return 0;
}

s32 event_handle(void* app_data,s32 event,s32 data1,s32 data2)
{
    int ret = 0;
    Playctx *ctx = (Playctx *)app_data;
    switch(event) {
        case AIC_PLAYER_EVENT_PLAY_END:
            if (ctx != NULL && ctx->cb != NULL) {
                ctx->cb->OnPlaybackComplete();
            }
            MEDIA_INFO_LOG("player_end\n");
            break;
        case AIC_PLAYER_EVENT_PLAY_TIME:
            break;
        default:
            break;
    }
    return ret;
}

int32_t Player::Prepare()
{
    MEDIA_INFO_LOG("process in");
    struct aicfb_alpha_config alpha = {0};
    if (g_playerCtx == NULL) {
        return PLAYER_INIT_ERR;
    }
    g_playerCtx->renderDev = rt_device_find("aicfb");
    if (g_playerCtx->renderDev == NULL) {
        return PLAYER_RENDER_ERR;
    }
    if (g_renderPower == 0) {
        rt_device_control(g_playerCtx->renderDev, AICFB_POWERON, 0);
        g_renderPower = 1;
    }
    //store alpha
    g_playerCtx->alpha_bak.layer_id = AICFB_LAYER_TYPE_UI;
    rt_device_control(g_playerCtx->renderDev, AICFB_GET_ALPHA_CONFIG, &g_playerCtx->alpha_bak);

    //set alpha
    alpha.layer_id = AICFB_LAYER_TYPE_UI;
    alpha.enable = 1;
    alpha.mode = 1;
    alpha.value = 0; // TODO:
    rt_device_control(g_playerCtx->renderDev, AICFB_UPDATE_ALPHA_CONFIG, &alpha);

    g_playerCtx->player = aic_player_create(NULL);
    if (g_playerCtx->player == NULL) {
        MEDIA_ERR_LOG("only support one player");
        return PLAYER_CREATE_ERR;
    }
    aic_player_set_event_callback(g_playerCtx->player, g_playerCtx, event_handle);
    return 0;
}

int32_t Player::Play()
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Play();
    return 0;
}

bool Player::IsPlaying()
{
    // MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("ptr null");
    //     return false;
    // }
    // return player_->IsPlaying();
    return 0;
}

int32_t Player::Pause()
{
    // MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Pause();
    return 0;
}

int32_t Player::Stop()
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Stop();
    return 0;
}

int32_t Player::Rewind(int64_t mSeconds, int32_t mode)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Rewind(mSeconds, mode);
    return 0;
}

int32_t Player::SetVolume(float leftVolume, float rightVolume)
{
    MEDIA_INFO_LOG("process in");
    // CHK_NULL_RETURN(player_);
    // return player_->SetVolume(leftVolume, rightVolume);
    return 0;
}

#ifndef SURFACE_DISABLED
int32_t Player::SetVideoSurface(Surface *surface)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->SetSurface(surface);
    return 0;
}
#endif

bool Player::IsSingleLooping()
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("ptr null");
    //     return false;
    // }
    // return player_->IsSingleLooping();
    return 0;
}

int32_t Player::GetCurrentTime(int64_t &time) const
{
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->GetCurrentPosition(time);
    return 0;
}

int32_t Player::GetDuration(int64_t &durationMs) const
{
    // MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->GetDuration(durationMs);
    return 0;
}

int32_t Player::GetVideoWidth(int32_t &videoWidth)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->GetVideoWidth(videoWidth);
    return 0;
}

int32_t Player::GetVideoHeight(int32_t &videoHeight)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->GetVideoHeight(videoHeight);
     return 0;
}

int32_t Player::Reset()
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Reset();
    return 0;
}

int32_t Player::Release()
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->Release();
    return 0;
}

void Player::SetPlayerCallback(const std::shared_ptr<PlayerCallback> &cb)
{
    MEDIA_INFO_LOG("process in");
    if (g_playerCtx == NULL) {
        return PLAYER_INIT_ERR;
    }
    g_playerCtx->cb = cb;
}

int32_t Player::EnableSingleLooping(bool loop)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->SetLoop(loop);
    return 0;
}

int32_t Player::GetPlayerState(int32_t &state) const
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return PLAYER_STATE_ERROR;
    // }
    // return player_->GetPlayerState(state);
    return 0;
}

int32_t Player::SetPlaybackSpeed(float speed)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->SetPlaybackSpeed(speed);
    return 0;
}

int32_t Player::GetPlaybackSpeed(float &speed)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->GetPlaybackSpeed(speed);
    return 0;
}

int32_t Player::SetAudioStreamType(int32_t type)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->SetAudioStreamType(type);
    return 0;
}

void Player::GetAudioStreamType(int32_t &type)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {
    //     MEDIA_ERR_LOG("player_ null");
    //     return;
    // }
    // player_->GetAudioStreamType(type);
}

int32_t Player::SetParameter(const Format &params)
{
    MEDIA_INFO_LOG("process in");
    // if (player_ == nullptr) {`
    //     MEDIA_ERR_LOG("player null");
    //     return -1;
    // }
    // return player_->SetParameter(params);
    return 0;
}
}  // namespace Media
}  // namespace OHOS
