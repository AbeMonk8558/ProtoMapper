#pragma once

// Contains all the declarations/definitions that are exported outside the DLL

#if defined(_WIN64) || defined(_WIN32)
    #ifdef API_EXPORT
        #define CGEN_API __declspec(dllexport)
    #else
        #define CGEN_API __declspec(dllimport)
    #endif
#else
    #ifdef API_EXPORT
        #define CGEN_API __attribute__((visibility("default")))
    #else
        #define CGEN_API
    #endif
#endif

#ifdef __cplusplus
    extern "C" {
#endif

#define BBOX_SIZE 4

typedef struct POINT {
  double x;
  double y;
} POINT;

// OpenCV works with integer points, but the API requires double points.
// Program accepts double points, but returns integer points.
typedef struct POINT_I {
    int x;
    int y;
} POINT_I;

// This struct is for API purposes
typedef struct PointArray3D {
  POINT_I ***array;
  int size;
  int *sizes2D;
  int **sizes3D;
  int bBox[BBOX_SIZE];
} PointArray3D;

CGEN_API PointArray3D* generate_cartogram(
  /* The polygons that make up each territory */
  POINT ***contours, 
  /* The total number of contours */
  int n_contours, 
  /* The total number of polygons */
  int n_polygons,
  /* The size of each contour */
  int *contour_sizes,
  /* The size of each polygon that makes up each contour */
  int *polygon_sizes,
  /* The width of the box that makes up the "map" */
  int width,
  /* The heigh of the box that makes up the "map" */
  int height,
  /* Contains the data for each contour/region (size is the same as contours) */
  double *data);

CGEN_API void free_PointArray3D(PointArray3D *obj);

#ifdef __cplusplus
    }
#endif