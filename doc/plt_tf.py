#!/usr/bin/env python3

import matplotlib.pyplot as plt
import numpy as np


def calcCoeffs(dBgain, f0, Fs, S):
	A = np.pow(10, dBgain/40)
	w0 = 2*np.pi*f0/Fs
	alpha = np.sin(w0)/2*np.sqrt((A+1/A)*(1/S-1)+2)

	b0 = A*((A+1)-(A-1)*np.cos(w0)+2*np.sqrt(A)*alpha)
	b1 = 2*A*((A-1)-(A+1)*np.cos(w0))
	b2 = A*((A+1)-(A-1)*np.cos(w0)-2*np.sqrt(A)*alpha)
	a0 = (A+1)+(A-1)*np.cos(w0)+2*np.sqrt(A)*alpha
	a1 = -2*((A-1)+(A+1)*np.cos(w0))
	a2 = (A+1)+(A-1)*np.cos(w0)-2*np.sqrt(A)*alpha

	b0 /= a0
	b1 /= a0
	b2 /= a0
	a1 /= a0
	a2 /= a0
	a0 /= a0

	f = np.linspace(20,20e3,10000)
	w = 2*np.pi*f
	Omega = w/Fs
	z = np.exp(1j*Omega)

	H = (b0 + b1*z**(-1) + b2*z**(-2))/(a0 + a1*z**(-1) + a2*z**(-2))

	return (f, 20*np.log10(np.abs(H)), 180/np.pi*np.angle(H))


dBgain = 3.0
f0 = 175.0
Fs = 44100.0
S = 1.0
f, H, angle = calcCoeffs(dBgain, f0, Fs, S)

fig, ax = plt.subplots(1,2,figsize=(10,5))
line1 = ax[0].plot(f, H)
line2 = ax[1].plot(f, angle)
fig.suptitle("Biquad IIR Filter: "+
             f"dBgain={dBgain:.1f}dB f0={f0:.1f}Hz Fs={Fs:.1f}Hz S={S:.1f}")

ax[0].set_xscale("log", base=10)
ax[0].grid(True, which="both")
ax[0].set_title("Magnitude")
ax[0].set_xlabel("Frequency [Hz]")
ax[0].set_ylabel("Magnitude [dB]")

ax[1].set_xscale("log", base=10)
ax[1].grid(True, which="both")
ax[1].set_title("Phase")
ax[1].set_xlabel("Frequency [Hz]")
ax[1].set_ylabel("Phase [°]")

plt.show()
