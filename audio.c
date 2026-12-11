#include "audio.h"
#include <stdio.h>
#include <string.h>

void list_pcm(void){
	char **hints, **n;
	int err;

	err = snd_device_name_hint(-1, "pcm", (void ***)&hints);

	if(err < 0){
		fprintf(stderr, "Failed to get pcm name hints: %s\n", snd_strerror(err));
		return;
	}

	n = hints;

	while(*n){
		char *name = snd_device_name_get_hint(*n, "NAME");
		char *desc = snd_device_name_get_hint(*n, "DESC");
		char *ioid = snd_device_name_get_hint(*n, "IOID");

		printf("%s\n", name);
		printf("  %s\n", desc);

		if(ioid)
			printf("  IO: %s\n\n", ioid);
		else
			printf("  IO: input & output\n\n");

		if(name) free(name);
		if(desc) free(desc);
		if(ioid) free(ioid);

		n++;
	}

	snd_device_name_free_hint((void**)hints);
}

snd_pcm_t *open_pcm(const char *pcm, snd_pcm_stream_t stream){
	snd_pcm_t *handle;
	snd_pcm_hw_params_t *params;
	snd_pcm_uframes_t buffer_size = BUFFER_SIZE;
	snd_pcm_uframes_t period_size = PERIOD_SIZE;
	unsigned int rate = SAMPLE_RATE;
	int dir = 0;
	int err;

	// SND_PCM_STREAM_PLAYBACK or SND_PCM_STREAM_CAPTURE
	if((err=snd_pcm_open(&handle, pcm, stream, 0)) < 0){
		fprintf(stderr, "Failed to open %s: %s\n", pcm, snd_strerror(err));
		return NULL;
	}

	// function with set_xxx_near need a pointer variable to store
	// the value which was actually set

	snd_pcm_hw_params_alloca(&params);
	snd_pcm_hw_params_any(handle, params);
	// 3. Zugriffsmethode setzen (Interleaved: LRLR)
	snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);

	snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_FLOAT_LE);

	// 5. Kanäle und Samplerate aus sfinfo übernehmen
	snd_pcm_hw_params_set_channels(handle, params, NUM_CHANNELS);
	snd_pcm_hw_params_set_rate_near(handle, params, &rate, 0);

	// adjust buffer & period size in order for progress handle to work
	snd_pcm_hw_params_set_buffer_size_near(handle, params, &buffer_size);
	// dir = 0 size is exactly the given value
	// dir < 0 or dir > 0 means the size is slightly smaller or greater
	snd_pcm_hw_params_set_period_size_near(handle, params, &period_size, &dir);

	// 6. Parameter auf das Gerät anwenden
	snd_pcm_hw_params(handle, params);

	return handle;
}

void *play(void *arg){
	AudioData *audio_data = (AudioData *)arg;
	snd_pcm_t *pcm_in = audio_data->pcm_in;
	snd_pcm_t *pcm_out = audio_data->pcm_out;
	float *inbuf = audio_data->inbuf;
	float *outbuf = audio_data->outbuf;

	hbEQ *eq = audio_data->eq;
	double last_dBgain = atomic_load(&eq->dBgain);
	double current_dBgain;
	double last_f0 = atomic_load(&eq->f0);
	double current_f0;
	double last_S = atomic_load(&eq->S);
	double current_S;

	snd_pcm_sframes_t frames_read;
	snd_pcm_sframes_t frames_written;

	while(audio_data->playing){
		frames_read = snd_pcm_readi(pcm_in, inbuf, PERIOD_SIZE);

		if(frames_read < 0){
			if(frames_read == -EPIPE){
				fprintf(stderr, "Overrun! Restarting Capture PCM...\n");
				snd_pcm_prepare(pcm_in);
			}
			else{
				fprintf(stderr, "Read error: %s\n", snd_strerror(frames_read));
			}
			continue;
		}

		current_dBgain = atomic_load(&eq->dBgain);
		current_f0 = atomic_load(&eq->f0);
		current_S = atomic_load(&eq->S);

		if(current_dBgain != last_dBgain || current_f0 != last_f0 || current_S != last_S){
			calcCoeffs(current_dBgain, current_f0, 44100.0, current_S, eq);
			last_dBgain = current_dBgain;
			last_f0 = current_f0;
			last_S = current_S;
		}

		applyFilter(inbuf, outbuf, eq, frames_read);

		frames_written = snd_pcm_writei(pcm_out, outbuf, frames_read);

    	if(frames_written < 0){
    		if(frames_written == -EPIPE){
            	// Underrun: ALSA hat keine Daten mehr, wir müssen das Gerät neu starten
            	fprintf(stderr, "Underrun! Restarting Playback PCM...\n");
            	snd_pcm_prepare(pcm_out);
				snd_pcm_writei(pcm_out, outbuf, PERIOD_SIZE);
				snd_pcm_writei(pcm_out, outbuf, PERIOD_SIZE);
        	}
        	else{
            	fprintf(stderr, "Write error!: %s\n", snd_strerror(frames_written));
        	}
    	}
	}
}
