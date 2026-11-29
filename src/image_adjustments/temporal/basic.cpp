#include "basic.hpp"
#include <cmath>

void offset(float *data, float adj, ssize_t num_points) {
  float adj_scaled = adj / 100.0f;
  for (ssize_t i = 0; i < num_points; i++) {
    data[i] = data[i] + adj_scaled;
  }
}

void lift(float *data, float adj, ssize_t num_pts) {
  float adj_scaled = adj / 100.0f;
  for (ssize_t i = 0; i < num_pts; i++) {
    data[i] = (1 - adj_scaled) * data[i] + adj_scaled;
  }
}

void gain(float *data, float adj, ssize_t num_points) {
  float adj_scaled = adj / 100.0f;
  for (ssize_t i = 0; i < num_points; i++) {
    data[i] = adj_scaled * data[i];
  }
}

void gamma(float *data, float adj, ssize_t num_points) {
  float adj_scaled = adj / 100.0f;
  for (ssize_t i = 0; i < num_points; i++) {
    data[i] = pow(data[i], adj_scaled);
  }
}
