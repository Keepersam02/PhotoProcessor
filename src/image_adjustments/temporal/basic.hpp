#include <sys/types.h>

void offset(float *im, int adj);

void lift(float *data, float adj, ssize_t num_pts);

void gain(float *data, float adj, ssize_t num_points);

void gamma(float *data, float adj, ssize_t num_points);
