/****************************** Inclusions. **********************************/

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "cartogram.h"

/******************************** Definitions. *******************************/

/* We remove areas less than AREA_THRESHOLD * (area of bounding box). */
#define AREA_THRESHOLD (1e-12)

/**************************** Function prototypes. ***************************/

void make_region (void);
void remove_tiny_polygons (void);

/*****************************************************************************/


/*****************************************************************************/
/* Function to determine polygon area. This is needed to remove polygons     */
/* zero area and determine the average population.                            */
/* The problem in short is to find the area of a polygon whose vertices are  */
/* given. Recall Stokes' theorem in 3d for a vector field v:                 */
/* integral[around closed curve dA]v(x,y,z).ds =                             */
/*                                          integral[over area A]curl(v).dA. */
/* Now let v(x,y,z) = (0,Q(x,y),0) and dA = (0,0,dx*dy). Then                */
/* integral[around closed curve dA]Q(x,y)dy =                                */
/*                                         integral[over area A]dQ/dx*dx*dy. */
/* If Q = x:                                                                 */
/* A = integral[over area A]dx*dy = integral[around closed curve dA]x dy.    */
/* For every edge from (x[i],y[i]) to (x[i+1],y[i+1]) there is a             */
/* parametrization                                                           */
/* (x(t),y(t)) = ((1-t)x[i]+t*x[i+1],(1-t)y[i]+t*y[i+1]), 0<t<1              */
/* so that the path integral along this edge is                              */
/* int[from 0 to 1]{(1-t)x[i]+t*x[i+1]}(y[i+1]-y[i])dt =                     */
/*                                          0.5*(y[i+1]-y[i])*(x[i]+x[i+1]). */
/* Summing over all edges yields:                                            */
/* Area = 0.5*[(x[0]+x[1])(y[1]-y[0]) + (x[1]+x[2])(y[2]-y[1]) + ...         */
/*               ... + (x[n-1]+x[n])(y[n]-y[n-1]) + (x[n]+x[0])(y[0]-y[n])]. */
/* ArcGIS treats a clockwise direction as positive, so that there is an      */
/* additional minus sign.                                                    */

double polygon_area (int ncrns, POINT *polygon)
{
  double area = 0.0;
  int i;

  for (i=0; i<ncrns-1; i++)
    area -=
      0.5 * (polygon[i].x+polygon[i+1].x) * (polygon[i+1].y-polygon[i].y);
  return area -= 0.5 * (polygon[ncrns-1].x+polygon[0].x) *
          (polygon[0].y-polygon[ncrns-1].y);
}

double polygon_perimeter (int ncrns, POINT *polygon) {
  double perimeter = 0.0;
  for (int i=0; i<ncrns - 1; i++){
    perimeter += sqrt((polygon[i+1].x - polygon[i].x) * (polygon[i+1].x - polygon[i].x) +
      (polygon[i+1].y - polygon[i].y) * (polygon[i+1].y - polygon[i].y));
  }
  return perimeter + sqrt((polygon[0].x - polygon[ncrns-1].x) * (polygon[0].x - polygon[ncrns-1].x) +
    (polygon[0].y - polygon[ncrns-1].y) * (polygon[0].y - polygon[ncrns-1].y));
}

/*****************************************************************************/
/********************* Function to remove tiny polygons. *********************/

void remove_tiny_polygons (void) {
  
  /* Find out whether there are any tiny polygons. */
  
  BOOLEAN *poly_has_tiny_area = (BOOLEAN*) calloc(n_poly, sizeof(BOOLEAN));
  for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
    poly_has_tiny_area[poly_indx] =
      (fabs(polygon_area(n_polycorn[poly_indx], polycorn[poly_indx])) <
       AREA_THRESHOLD * (map_maxx - map_minx) * (map_maxy - map_miny));
  }
  int n_non_tiny_poly = 0;
  for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
    n_non_tiny_poly += !(poly_has_tiny_area[poly_indx]);
  }
  if (n_non_tiny_poly < n_poly) {   
    /* If there are tiny polygons, we replace the original polygons by the   */
    /* subset of non-tiny polygons.                                          */
    
    int *n_non_tiny_polycorn = (int*) malloc(n_non_tiny_poly * sizeof(int));
    int *non_tiny_polygon_id = (int*) malloc(n_non_tiny_poly * sizeof(int));
    n_non_tiny_poly = 0;
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      if (!poly_has_tiny_area[poly_indx]) {
	n_non_tiny_polycorn[n_non_tiny_poly] = n_polycorn[poly_indx];
	non_tiny_polygon_id[n_non_tiny_poly] = polygon_id[poly_indx];
	n_non_tiny_poly++;
      }
    }
    POINT **non_tiny_polycorn =
      (POINT**) malloc(n_non_tiny_poly * sizeof(POINT*));
    for (int poly_indx = 0; poly_indx < n_non_tiny_poly; poly_indx++) {
      non_tiny_polycorn[poly_indx] =
	(POINT*) malloc(n_non_tiny_polycorn[poly_indx] * sizeof(POINT));
    }
    n_non_tiny_poly = 0;
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      if (!poly_has_tiny_area[poly_indx]) {
	for (int corn_indx = 0;
	     corn_indx < n_polycorn[poly_indx];
	     corn_indx++) {
	  non_tiny_polycorn[n_non_tiny_poly][corn_indx].x =
	    polycorn[poly_indx][corn_indx].x;
	  non_tiny_polycorn[n_non_tiny_poly][corn_indx].y =
	    polycorn[poly_indx][corn_indx].y;
	}
	n_non_tiny_poly++;
      }
    }
    
    /* Free the memory used by the original polygons. */
    
    free(polygon_id);
    free(n_polycorn);
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      free(polycorn[poly_indx]);
    }
    free(polycorn);
    
    /* Copy the non-tiny polygons to the variables used by the original      */
    /* polygons.                                                             */
    
    n_poly = n_non_tiny_poly;
    polygon_id = (int*) malloc(n_poly * sizeof(int));
    n_polycorn = (int*) malloc(n_poly * sizeof(int));
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      polygon_id[poly_indx] = non_tiny_polygon_id[poly_indx];
      n_polycorn[poly_indx] = n_non_tiny_polycorn[poly_indx];
    }
    polycorn = (POINT**) malloc(n_poly * sizeof(POINT*));
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      polycorn[poly_indx] =
	(POINT*) malloc(n_polycorn[poly_indx] * sizeof(POINT));
    }    
    for (int poly_indx = 0; poly_indx < n_poly; poly_indx++) {
      for (int corn_indx = 0; corn_indx < n_polycorn[poly_indx]; corn_indx++) {
	polycorn[poly_indx][corn_indx].x =
	  non_tiny_polycorn[poly_indx][corn_indx].x;
	polycorn[poly_indx][corn_indx].y =
	  non_tiny_polycorn[poly_indx][corn_indx].y;	
      }
    }
    
    /* Free the memory used by the temporary storage for the non-tiny        */
    /* polygons.                                                             */
    
    free(non_tiny_polygon_id);
    for (int poly_indx = 0; poly_indx < n_non_tiny_poly; poly_indx++) {
      free(non_tiny_polycorn[poly_indx]);
    }
    free(non_tiny_polycorn);
    free(n_non_tiny_polycorn);
  }
  free(poly_has_tiny_area);
  
  return;
}

/*****************************************************************************/
/* Function to make regions from polygons. Region IDs in the .gen file must  */
/* be nonnegative.                                                           */

void make_region (void)
{
  BOOLEAN repeat;
  int i, j, last_id, min_id;
  
   /* Compute which polygons are holes */
  poly_is_hole = calloc(n_poly, sizeof(int));
  for(j=0; j<n_poly; j++) {
    if(polygon_area(n_polycorn[j], polycorn[j]) < 0 ) {
      poly_is_hole[j] = TRUE;
    } else {
      poly_is_hole[j] = FALSE;
    }
  }
  
  n_reg = 0;                                 /* Count the number of regions. */
  max_id = min_id = polygon_id[0];
  for (j=0; j<n_poly; j++) {       /* -99999 is a special ID. Such polygons  */
    if (polygon_id[j] == -99999)   /* will be assigned to the same region as */
      continue;                    /* the polygon immediately before it.     */
    if (polygon_id[j]>max_id || polygon_id[j]<min_id)
      n_reg++;
    else {
      repeat = FALSE;
      for (i=0; i<j; i++)
  if (polygon_id[j] == polygon_id[i]) {
          repeat = TRUE;
          break;
        }
      if (!repeat)
        n_reg++;
    }
    max_id = MAX(max_id, polygon_id[j]);
    min_id = MIN(min_id, polygon_id[j]);
  }
  if (min_id < 0) {
    //"ERROR: Negative region identifier %i.\n"
    exit(1);
  }
  region_id = (int*) malloc(n_reg * sizeof(int));       /* Match region IDs. */
  region_na = (int*) calloc(n_reg, sizeof(int));
  region_perimeter = (double*) calloc(n_reg, sizeof(double));
  n_reg = 0;
  max_id = min_id = polygon_id[0];
  for (j=0; j<n_poly; j++) {
    if (polygon_id[j] == -99999)
      continue;
    if (polygon_id[j]>max_id || polygon_id[j]<min_id)
      region_id[n_reg++] = polygon_id[j];
    else {
      repeat = FALSE;
      for (i=0; i<j; i++)
        if (polygon_id[j] == polygon_id[i]) {
          repeat = TRUE;
          break;
        }
      if (!repeat)
  region_id[n_reg++] = polygon_id[j];
    }
    max_id = MAX(max_id, polygon_id[j]);
    min_id = MIN(min_id, polygon_id[j]);
  }
  
  /* region_id[i] takes as input C's internal identifier for the region and  */
  /* assumes the value of the ID in the .gen file.                           */
  /* region_id_inv[i] does the opposite. Its input is an ID from the .gen    */
  /* file. Its value is the internal identifier used by C.                   */
  
  region_id_inv = (int*) malloc((max_id+1) * sizeof(int));
  for (i=0; i<=max_id; i++)                 /* -1 for unused IDs that do not */
    region_id_inv[i] = -1;                  /* appear in the .gen file.      */
  for (i=0; i<n_reg; i++)
    region_id_inv[region_id[i]] = i;
  n_polyinreg = (int*) calloc(n_reg, sizeof(int));  /* Which polygons con-   */
  polyinreg = (int**) malloc(n_reg * sizeof(int*)); /* tribute to which      */
  last_id = polygon_id[0];                          /* region?               */
  for (j=0; j<n_poly; j++) {
    if (polygon_id[j] != -99999) {
      n_polyinreg[region_id_inv[polygon_id[j]]]++;
      last_id = polygon_id[j];
    }
    else
      n_polyinreg[region_id_inv[last_id]]++;
  }
  for (j=0; j<n_reg; j++)
    polyinreg[j] = (int*) malloc(n_polyinreg[j] * sizeof(int));
  for (j=0; j<n_reg; j++)
    n_polyinreg[j] = 0;
  last_id = polygon_id[0];
  for (j=0; j<n_poly; j++) {
    if (polygon_id[j] != -99999) {
      polyinreg[region_id_inv[polygon_id[j]]]
  [n_polyinreg[region_id_inv[polygon_id[j]]]++] = j;
      last_id = polygon_id[j];
    }
    else
      polyinreg[region_id_inv[last_id]]
	[n_polyinreg[region_id_inv[last_id]]++] = j;
  }
  
  return;
}

/*****************************************************************************/
/******************* Function to process map information. ********************/

/* Modified to API format */
void read_contours(POINT*** contours, int n_contours, int n_polygons, int* contour_sizes, int* polygon_sizes, int width, int height)
{
  if (n_contours <= 0 || n_polygons <= 0 || width <= 0 || height <= 0 || n_contours > n_polygons)
  {
    exit(1);
  }

  // Fill in bounding box variables
  map_minx = 0;
  map_maxx = width - 1;
  map_miny = 0;
  map_maxy = height - 1;

  // Fill in polygon and contour data
  n_reg = n_contours;
  n_poly = n_polygons;

  n_polycorn = polygon_sizes;

  // n_polycorn = (int*)malloc(sizeof(int) * n_polygons);
  // memcpy(n_polycorn, polygon_sizes, n_polygons * sizeof(n_polycorn[0]));

  polycorn = (POINT**)malloc(sizeof(POINT*) * n_polygons);
  polygon_id = (int*)malloc(sizeof(int) * n_polygons);

  int polygon_ctr = 0;

  // Iterate through each contour
  for (int i = 0; i < n_contours; i++)
  {
    // Iterate through each polygon in that contour
    for (int j = 0; j < contour_sizes[i]; j++)
    {
      polycorn[polygon_ctr] = contours[i][j];
      // polycorn[polygon_ctr] = (POINT*)malloc(sizeof(POINT) * polygon_sizes[polygon_ctr]);
      // memcpy(polycorn[polygon_ctr], contours[i][j], polygon_sizes[polygon_ctr] * sizeof(polycorn[polygon_ctr][0]));

      // Look at make_region()
      // MAYBE? polygon_id[polygon_ctr] = (j > 0) ? HOLE_OF_PREVIOUS_VAL : i;

      polygon_id[polygon_ctr] = i;

      polygon_ctr++;
    }
  }

  remove_tiny_polygons();
  make_region();

}

// Modified to API format: reads data for regions
void read_data(double* data)
{
  target_area = data;
  // target_area = (double*)malloc(n_reg * sizeof(double));
  // memcpy(target_area, data, n_reg * sizeof(target_area[0]));
}
