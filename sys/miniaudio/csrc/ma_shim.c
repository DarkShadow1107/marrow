#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_ENCODING
#define MA_NO_DECODING
#include "miniaudio.h"
#include <stdint.h>

uint32_t marrow_ma_version_major(void) {
    return (uint32_t)MA_VERSION_MAJOR;
}

uint32_t marrow_ma_version_minor(void) {
    return (uint32_t)MA_VERSION_MINOR;
}

uint32_t marrow_ma_version_revision(void) {
    return (uint32_t)MA_VERSION_REVISION;
}

int32_t marrow_ma_probe_context(void) {
    ma_context ctx;
    ma_result res = ma_context_init(NULL, 0, NULL, &ctx);
    if (res != MA_SUCCESS) {
        return (int32_t)res;
    }
    ma_context_uninit(&ctx);
    return (int32_t)MA_SUCCESS;
}

static void marrow_ma_tone_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    (void)pInput;
    ma_waveform* pWave = (ma_waveform*)pDevice->pUserData;
    if (pWave != NULL) {
        ma_waveform_read_pcm_frames(pWave, pOutput, (ma_uint64)frameCount, NULL);
    }
}

int32_t marrow_ma_play_tone_ms(double freq_hz, uint32_t duration_ms, float volume) {
    ma_waveform_config wave_cfg = ma_waveform_config_init(
        ma_format_f32,
        2,
        48000,
        ma_waveform_type_sine,
        (double)volume,
        freq_hz
    );
    ma_waveform wave;
    ma_result res = ma_waveform_init(&wave_cfg, &wave);
    if (res != MA_SUCCESS) {
        return (int32_t)res;
    }

    ma_device_config dev_cfg = ma_device_config_init(ma_device_type_playback);
    dev_cfg.playback.format = ma_format_f32;
    dev_cfg.playback.channels = 2;
    dev_cfg.sampleRate = 48000;
    dev_cfg.dataCallback = marrow_ma_tone_callback;
    dev_cfg.pUserData = &wave;

    ma_device dev;
    res = ma_device_init(NULL, &dev_cfg, &dev);
    if (res != MA_SUCCESS) {
        ma_waveform_uninit(&wave);
        return (int32_t)res;
    }

    res = ma_device_start(&dev);
    if (res == MA_SUCCESS) {
        ma_sleep(duration_ms);
    }

    ma_device_uninit(&dev);
    ma_waveform_uninit(&wave);
    return (int32_t)res;
}
