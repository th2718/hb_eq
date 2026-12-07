#include "audio.h"
#include "ui.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>

int main(int argc, char *argv[]){
	float *inbuf, *outbuf;
	hbEQ eq;
	snd_pcm_t *pcm_in, *pcm_out;
	pthread_t audio_id;

	inbuf = (float *)malloc(sizeof(float)*BUFFER_SIZE*NUM_CHANNELS);
	outbuf = (float *)malloc(sizeof(float)*BUFFER_SIZE*NUM_CHANNELS);

	if(inbuf == NULL || outbuf == NULL){
		perror("");
		return EXIT_FAILURE;
	}

	memset(inbuf, 0, sizeof(float)*BUFFER_SIZE*NUM_CHANNELS);
	memset(outbuf, 0, sizeof(float)*BUFFER_SIZE*NUM_CHANNELS);

	pcm_in = open_pcm("default", SND_PCM_STREAM_CAPTURE);
	pcm_out = open_pcm("pipewire", SND_PCM_STREAM_PLAYBACK);

	if(pcm_in == NULL || pcm_out == NULL){
		return EXIT_FAILURE;
	}

	AudioData audio_data = {
		pcm_in,
		pcm_out,
		inbuf,
		outbuf,
		&eq,
		1
	};

	initFilter(&eq);
	// dBgain, f0, Fs, S
	calcCoeffs(4.5, 175.0, 44100.0, 1.0, &eq);
	pthread_create(&audio_id, NULL, play, &audio_data);

	setenv("GSK_RENDERER", "cairo", 0);
	GtkApplication *app = gtk_application_new("org.th2718.hbeq", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(activate), &eq);

	int status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);

	audio_data.playing = 0;
	pthread_join(audio_id, NULL);
	free(inbuf);
	free(outbuf);
	snd_pcm_close(pcm_in);
	snd_pcm_close(pcm_out);

	return EXIT_SUCCESS;
}
