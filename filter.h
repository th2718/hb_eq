#ifndef FILTER_H
#define FILTER_H

#include <stddef.h> // size_t
#include <stdatomic.h>

typedef struct {
    double a[3];
    double b[3];
    double xL1;
    double xL2;
    double xR1;
    double xR2;
    double yL1;
    double yL2;
    double yR1;
    double yR2;
	_Atomic double dBgain;
	_Atomic double f0;
	_Atomic double S;
}hbEQ;

void initFilter(hbEQ *eq);
void calcCoeffs(double dBgain, double f0, double Fs, double S, hbEQ *eq);
void applyFilter(float *input, float *output, hbEQ *eq, size_t frames);

#endif
