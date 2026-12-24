// SoundArchivePlayer::detail_SetupSoundImpl, on its own: the rest of snd_SoundArchivePlayer.cpp only matches
// with -ipa file, this function only without it. Matching form of SoundInstanceManager::Alloc (a result local
// in the clamp, see snd_SoundInstanceManager.h) found by an anonymous donor.
#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

inline bool SoundArchivePlayer::IsAvailable() const {
    if (mSoundArchive == NULL) {
        return false;
    }

    return mSoundArchive->IsAvailable();
}

inline SoundPlayer& SoundArchivePlayer::GetSoundPlayer(u32 idx) {
    return mSoundPlayers[idx];
}

SoundStartable::StartResult SoundArchivePlayer::detail_SetupSoundImpl(
    SoundHandle* pHandle, u32 id, detail::BasicSound::AmbientArgInfo* pArgInfo,
    SoundActor* pActor, bool hold, const StartInfo* pStartInfo) {

    if (!IsAvailable()) {
        return START_ERR_NOT_AVAILABLE;
    }

    if (pHandle->IsAttachedSound()) {
        pHandle->DetachSound();
    }

    SoundArchive::SoundInfo sndInfo;
    if (!mSoundArchive->ReadSoundInfo(id, &sndInfo)) {
        return START_ERR_INVALID_SOUNDID;
    }

    StartInfo::StartOffsetType startType = StartInfo::START_OFFSET_TYPE_MILLISEC;
    int startOffset = 0;
    int playerPriority = sndInfo.playerPriority;
    int actorPlayerId = sndInfo.actorPlayerId;

    if (pStartInfo != NULL) {
        if (pStartInfo->enableFlag & StartInfo::ENABLE_START_OFFSET) {
            startType = pStartInfo->startOffsetType;
            startOffset = pStartInfo->startOffset;
        }

        if (pStartInfo->enableFlag & StartInfo::ENABLE_PLAYER_PRIORITY) {
            playerPriority = pStartInfo->playerPriority;
        }

        if (pStartInfo->enableFlag & StartInfo::ENABLE_ACTOR_PLAYER_ID) {
            actorPlayerId = pStartInfo->actorPlayerId;
        }
    }

    int priority = playerPriority;
    if (hold) {
        priority--;
    }

    int ambientPriority = 0;
    if (pArgInfo != NULL) {
        ambientPriority =
            detail::BasicSound::GetAmbientPriority(*pArgInfo, id);
    }

    int allocPriority = priority + ambientPriority;
    allocPriority =
        ut::Clamp(allocPriority, 0, detail::BasicSound::PRIORITY_MAX);

    detail::ExternalSoundPlayer* pExtPlayer = NULL;
    if (pActor != NULL) {
        pExtPlayer = pActor->detail_GetActorPlayer(actorPlayerId);
        if (pExtPlayer == NULL) {
            return START_ERR_INVALID_PARAMETER;
        }
    }

    detail::SoundThread::AutoLock lock;

    SoundPlayer& rPlayer = GetSoundPlayer(sndInfo.playerId);
    if (!rPlayer.detail_CanPlaySound(allocPriority)) {
        return START_ERR_LOW_PRIORITY;
    }

    if (pExtPlayer != NULL) {
        if (!pExtPlayer->detail_CanPlaySound(allocPriority)) {
            return START_ERR_LOW_PRIORITY;
        }
    }

    detail::BasicSound* pSound = NULL;
    detail::SeqSound* pSeqSound = NULL;
    detail::StrmSound* pStrmSound = NULL;
    detail::WaveSound* pWaveSound = NULL;

    switch (mSoundArchive->GetSoundType(id)) {
    case SOUND_TYPE_SEQ: {
        pSeqSound = AllocSound(&mSeqSoundInstanceManager, id, priority,
                               ambientPriority, pArgInfo);
        if (pSeqSound == NULL) {
            return START_ERR_LOW_PRIORITY;
        }

        pSound = pSeqSound;
        break;
    }

    case SOUND_TYPE_STRM: {
        pStrmSound = AllocSound(&mStrmSoundInstanceManager, id, priority,
                                ambientPriority, pArgInfo);
        if (pStrmSound == NULL) {
            return START_ERR_LOW_PRIORITY;
        }

        pSound = pStrmSound;
        break;
    }

    case SOUND_TYPE_WAVE: {
        pWaveSound = AllocSound(&mWaveSoundInstanceManager, id, priority,
                                ambientPriority, pArgInfo);
        if (pWaveSound == NULL) {
            return START_ERR_LOW_PRIORITY;
        }

        pSound = pWaveSound;
        break;
    }

    default: {
        return START_ERR_INVALID_SOUNDID;
    }
    }

    if (!rPlayer.detail_AppendSound(pSound)) {
        pSound->Shutdown();
        return START_ERR_UNKNOWN;
    }

    switch (mSoundArchive->GetSoundType(id)) {
    case SOUND_TYPE_SEQ: {
        rPlayer.detail_AllocPlayerHeap(pSeqSound);

        SoundArchive::SeqSoundInfo info;
        if (!mSoundArchive->detail_ReadSeqSoundInfo(id, &info)) {
            pSeqSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        StartResult result =
            PrepareSeqImpl(pSeqSound, &sndInfo, &info, startType, startOffset);

        if (result == START_SUCCESS) {
            break;
        }

        pSeqSound->Shutdown();
        return result;
    }

    case SOUND_TYPE_STRM: {
        SoundArchive::StrmSoundInfo info;
        if (!mSoundArchive->detail_ReadStrmSoundInfo(id, &info)) {
            pStrmSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        StartResult result = PrepareStrmImpl(pStrmSound, &sndInfo, &info,
                                             startType, startOffset);

        if (result == START_SUCCESS) {
            break;
        }

        pStrmSound->Shutdown();
        return result;
    }

    case SOUND_TYPE_WAVE: {
        SoundArchive::WaveSoundInfo info;
        if (!mSoundArchive->detail_ReadWaveSoundInfo(id, &info)) {
            pWaveSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        StartResult result = PrepareWaveSoundImpl(pWaveSound, &sndInfo, &info,
                                                  startType, startOffset);

        if (result == START_SUCCESS) {
            break;
        }

        pWaveSound->Shutdown();
        return result;
    }

    default: {
        pSound->Shutdown();
        return START_ERR_INVALID_SOUNDID;
    }
    }

    if (pExtPlayer != NULL) {
        if (!pExtPlayer->AppendSound(pSound)) {
            pSound->Shutdown();
            return START_ERR_UNKNOWN;
        }
    }

    if (pActor != NULL) {
        pSound->AttachSoundActor(pActor);
    }

    if (hold) {
        pSound->SetPlayerPriority(playerPriority);
    }

    pHandle->detail_AttachSound(pSound);
    return START_SUCCESS;
}

} // namespace snd
} // namespace nw4r
