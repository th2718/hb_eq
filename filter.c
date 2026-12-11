#include "filter.h"
#include <math.h>

void initFilter(hbEQ *eq){
	// reset filter state
    eq->xL1 = 0;
    eq->xL2 = 0;
    eq->xR1 = 0;
    eq->xR2 = 0;
    eq->yL1 = 0;
    eq->yL2 = 0;
    eq->yR1 = 0;
    eq->yR2 = 0;

	atomic_store(&eq->dBgain, 3.0);
	atomic_store(&eq->f0, 175.0);
	atomic_store(&eq->S, 1.0);
}

void calcCoeffs(double dBgain, double f0, double Fs, double S, hbEQ *eq){
    double A = pow(10, dBgain/40);
    double w0 = 2*M_PI*f0/Fs;
    double alpha = sin(w0)/2*sqrt((A+1/A)*(1/S-1)+2);

    double b0 = A*((A+1)-(A-1)*cos(w0)+2*sqrt(A)*alpha);
    double b1 = 2*A*((A-1)-(A+1)*cos(w0));
    double b2 = A*((A+1)-(A-1)*cos(w0)-2*sqrt(A)*alpha);
    double a0 = (A+1)+(A-1)*cos(w0)+2*sqrt(A)*alpha;
    double a1 = -2*((A-1)+(A+1)*cos(w0));
    double a2 = (A+1)+(A-1)*cos(w0)-2*sqrt(A)*alpha;

    eq->b[0] = b0/a0;
    eq->b[1] = b1/a0;
    eq->b[2] = b2/a0;
    eq->a[0] = a0/a0;
    eq->a[1] = a1/a0;
    eq->a[2] = a2/a0;
}

void applyFilter(float *input, float *output, hbEQ *eq, size_t frames){
    // i = left, i+1 = right
    for(int i=0; i<frames*2; i+=2){
        // left channel
        double xL0 = (double)input[i];
        double yL0 = xL0*eq->b[0] + eq->xL1*eq->b[1] + eq->xL2*eq->b[2] -
                     eq->yL1*eq->a[1] - eq->yL2*eq->a[2];
        output[i] = (float)yL0;

        // update filter state
        eq->xL2 = eq->xL1;
        eq->xL1 = xL0;
        eq->yL2 = eq->yL1;
        eq->yL1 = yL0;

        // right channel
        double xR0 = (double)input[i+1];
        double yR0 = xR0*eq->b[0] + eq->xR1*eq->b[1] + eq->xR2*eq->b[2] -
                     eq->yR1*eq->a[1] - eq->yR2*eq->a[2];
        output[i+1] = (float)yR0;

        // update filter state
        eq->xR2 = eq->xR1;
        eq->xR1 = xR0;
        eq->yR2 = eq->yR1;
        eq->yR1 = yR0;
    }
}
