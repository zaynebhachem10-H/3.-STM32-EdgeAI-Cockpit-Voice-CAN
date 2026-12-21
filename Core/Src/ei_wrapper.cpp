#include "ei_wrapper.h"
#include "edge-impulse-sdk/classifier/ei_run_classifier.h"

static int16_t *g_audio_ptr = nullptr;

static int get_audio_signal_data(size_t offset, size_t length, float *out_ptr) {
    numpy::int16_to_float(&g_audio_ptr[offset], out_ptr, length);
    return 0;
}

extern "C" int run_voice_inference(int16_t *audio_buffer, uint32_t length, float *max_confidence) {
    g_audio_ptr = audio_buffer;

    signal_t signal;
    signal.total_length = length;
    signal.get_data = &get_audio_signal_data;

    ei_impulse_result_t result = { 0 };
    if (run_classifier(&signal, &result, false) != EI_IMPULSE_OK) {
        return -2;
    }

    int best_idx = -1;
    float best_val = 0.0f;
    for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
        if (result.classification[ix].value > best_val) {
            best_val = result.classification[ix].value;
            best_idx = (int)ix;
        }
    }

    *max_confidence = best_val;
    return (best_val >= 0.75f) ? best_idx : -1;
}
