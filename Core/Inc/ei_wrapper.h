#ifndef INC_EI_WRAPPER_H_
#define INC_EI_WRAPPER_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int run_voice_inference(int16_t *audio_buffer, uint32_t length, float *max_confidence);

#ifdef __cplusplus
}
#endif

#endif /* INC_EI_WRAPPER_H_ */
