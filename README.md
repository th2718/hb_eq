# HB_EQ a simple Low Shelv IIR Filter

I wanted to freshen up my Digital Signal Processing knowledge and improve my C programming skills. Since I have switched from Windows to Linux and had messed around with ALSA sound system, the idea to write a real time audio processing program came up my mind. It should be a simple equalizer as low shelf filter, which boosts the low bass frequency in the audio spectrum. I wanted it be fairly simple but a few design points came up:

- DSP math implemented in performant C code
- Getting realtime input and out from an audio library
- Making the program multithreaded for audio processing and an user interface
- Implementing an UI for dynamic parameter changes of the filter algorithm

## The Math behind it

I chose a biquadratic Infinite Inpulse Response Filter from the famous [Audio Cookbook](https://webaudio.github.io/Audio-EQ-Cookbook/audio-eq-cookbook.html) by Robert Bristow-Johnson. Biquadratic means the Transfer Function in the Z-Domain has got a second order Nominator and Denominator polynomial.

$$
\begin{equation}
H(z) = \frac{\dfrac{b_0}{a_0}+\dfrac{b_1}{a_0}z^{-1}+\dfrac{b_2}{a_0}z^{-1}}{1+\dfrac{a_1}{a_0}z^{-1}+\dfrac{a_2}{a_0}z^{-1}}
\end{equation}
$$

The audio cookbook provides equations to calculate the coefficients for software implemantation. Equation (1) shows the normalized transfer function which is basis for the differenze equation. If we apply the inverse Z-Transformation to the transfer function, we get the differenze equation. This equation can be implementet in software.

$$
\begin{equation}
y[n] = \frac{b_0}{a_0}x[n] + \frac{b_1}{a_0}x[n-1] + \frac{b_2}{a_0}x[n-2] - \frac{a_1}{a_0}y[n-1] - \frac{a_2}{a_0}y[n-2]
\end{equation}
$$

![bode](doc/tf.svg)