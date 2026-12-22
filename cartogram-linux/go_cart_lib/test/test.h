#pragma once

#include "cartogram.h"

// Also remove references to it in "fill_with_density1()", "main()", & "read_contours()"
// The "UO_TRUE/UO_FALSE" references whether the data is to be read from the function in test.c
#define UO_TRUE (9037459803279) // Numbers are arbitrary
#define UO_FALSE (9793875029384)
//#define USE_ORIGINAL (UO_FALSE)
#define TEST_FILE ("us_my_modified_map.json")
//#define USE_CUSTOM_DATA

extern double custom_data[];
extern int n_custom_data;

void output_test_cartogram(const POINT **corn, const char* file_name);
void read_test_contours(POINT ****contours, int *n_contours, int *n_polygons, int *width, int *height, int **contour_sizes,
  int **polygon_sizes, double **data, const char *file_name);
void read_sample_data_test();