#ifndef AUDIO_H
#define AUDIO_H

#include <alsa/asoundlib.h>
#include "filter.h"

#define BUFFER_SIZE (4096)
#define PERIOD_SIZE (BUFFER_SIZE/4)
#define SAMPLE_RATE (44100)
#define NUM_CHANNELS (2)

typedef struct {
	snd_pcm_t *pcm_in;
	snd_pcm_t *pcm_out;
	float *inbuf;
	float *outbuf;
	hbEQ *eq;
	_Atomic int playing;
} AudioData;

void list_pcm(void);
snd_pcm_t *open_pcm(const char *pcm, snd_pcm_stream_t stream);
void *play(void *arg);

#endif
