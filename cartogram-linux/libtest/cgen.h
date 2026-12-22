typedef struct {      /* Useful structure for coordinates in two dimensions. */
  double x;
  double y;
} POINT;

typedef struct PointArray3D {
  POINT ***array;
  int size;
  int *sizes2D;
  int **sizes3D;
} PointArray3D;

PointArray3D* generate_cartogram(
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