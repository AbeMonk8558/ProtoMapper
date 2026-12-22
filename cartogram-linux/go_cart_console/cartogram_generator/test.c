#include "cartogram.h"
#include <cjson/cJSON.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "test.h"

/* Variables for map. */

// ******** WHAT THE VARIABLES MEAN (the ones I have reason to bother with during conversion) *************

// n-reg: The number of different regions (territories)

// n-poly: The number of different polygons including polygons composing holes 
//         (one region may be composed of multiple polygons)
// polycorn: An 2D array storing each polygon as described in the above variable
//           (each polygon is an array of points)
// n_polycorn: An array storing the length of each polygon (number of coordinates)
//             in polycorn
// polygon_id: An array containing the id of the region that each polygon in polycorn belongs to

// map_maxx: The maximum x-value on the map's bounding box (coordinate system)
// map_maxy: The maximum y-value on the map's bounding box
// map_minx: The minimum x-value on the map's bounding box
// map_miny: The minimum y-value on the map's bounding box

// color: Stores the color of each region

// region_id: input = c array index of ID, output = GeoJson specified ID
// region_id_inv: input = GeoJson specified ID, output = c array index of ID

// n_polyinreg: The number of polygons in each region
// polyinreg: A 2D array consisting of arrays for each region containing the indexes (in polycorn) of each polygon in that region

// target_area: An array containing the data value for each region

// corn: The polygons that make up the cartogram

// **********************************************

// *************** Functions that have file or terminal stuff in them (meaning I need to edit or remove them) ***********

// main()
// process_json()
// print_usage()
// fill_with_density1()
// read_map()
// read_geojson()
// rescale_map()
// count_poly()
// count_corn()
// remove_tiny_polygons()
// make_region()
// ps_figure()

// ***********************************

#ifdef USE_CUSTOM_DATA
  double custom_data[] = { 92.0, 12.0, 69.0, 70.0 };
  int n_custom_data = sizeof(custom_data) / sizeof(double);
#endif

void output_test_cartogram(const POINT **corn)
{
  FILE *cartogram_file; 

  cJSON *json_root = cJSON_CreateObject();
  cJSON *json_contours = cJSON_AddArrayToObject(json_root, "Contours");

  for (int i = 0; i < n_reg; i++)
  {
    cJSON *json_contour = cJSON_CreateArray();
    cJSON_AddItemToArray(json_contours, json_contour);

    for (int j = 0; j < n_polyinreg[i]; j++)
    {
      cJSON *json_polygon = cJSON_CreateArray();
      cJSON_AddItemToArray(json_contour, json_polygon);

      int polygon_idx = polyinreg[i][j];

      for (int k = 0; k < n_polycorn[polygon_idx]; k++)
      {
        cJSON *json_point = cJSON_CreateObject();
        cJSON_AddItemToArray(json_polygon, json_point);

        cJSON_AddNumberToObject(json_point, "X", corn[polygon_idx][k].x);
        cJSON_AddNumberToObject(json_point, "Y", corn[polygon_idx][k].y);
      }
    }
  }

  cJSON *json_size = cJSON_CreateObject();
  cJSON_AddItemToObject(json_root, "Size", json_size);

  cJSON_AddNumberToObject(json_size, "Width", map_maxx + 1);
  cJSON_AddNumberToObject(json_size, "Height", map_maxy + 1);

  char *json_str = cJSON_Print(json_root);
  cJSON_Delete(json_root);

  if ((cartogram_file = fopen("/home/alex/cartogram/outputs/cartogram.json", "w")) == NULL)
  {
    fprintf(stderr, "The cartogram file could not be opened.\n");
    exit(1);
  }

  fprintf(cartogram_file, "%s", json_str);
  fflush(cartogram_file);

  fclose(cartogram_file);
  free(json_str);
}

void read_test_contours(POINT ****contours, int *n_contours, int *n_polygons, int *width, int *height, int **contour_sizes,
  int **polygon_sizes, double **data, const char *file_name)
{
  // NOTE: This file must be in the Linux virtual OS file system, not Windows
  FILE *contour_file;
  const char *file_dir = "/home/alex/cartogram/sources/";

  char *file_path = (char*)malloc(sizeof(char) * (strlen(file_dir) + strlen(file_name) + 1));
  strcpy(file_path, file_dir);
  strcat(file_path, file_name);
  
  if ((contour_file = fopen(file_path, "r")) == NULL)
  {
    fprintf(stderr, "Could not find the contour JSON file.\n");
    exit(1);
  }
  fprintf(stderr, "*** Reading contours from %s ***\n", file_path);

  free(file_path);

  char *json_str = NULL;
  int json_str_size = 0;

  int line_size = 0;
  char line[MAX_STRING_LENGTH];

  while (fgets(line, MAX_STRING_LENGTH, contour_file) != NULL)
  {
    line_size = strlen(line);

    // Eliminates carriage returns and newlines that mess with the growing json_str
    while (line[line_size - 1] == '\n' || line[line_size - 1] == '\r')
      line[--line_size] = '\0';

    if (line_size == 0)
      continue;

    if (json_str == NULL)
    {
      json_str = (char*)malloc(sizeof(char) * (line_size + 1));
      json_str_size = line_size;
      strncpy(json_str, line, line_size);
    }
    else
    {
      json_str = (char*)realloc(json_str, sizeof(char) * (json_str_size + line_size + 1));
      json_str_size += line_size;
      strncat(json_str, line, line_size);
    }
  }

  fclose(contour_file);

  int ctr1 = 0, ctr2 = 0, ctr3 = 0;

  cJSON *json_root = cJSON_Parse(json_str);
  free(json_str);

  cJSON *json_contours = cJSON_GetObjectItem(json_root, "Contours");
  cJSON *json_size = cJSON_GetObjectItem(json_root, "Size");

  *width = cJSON_GetObjectItem(json_size, "Width")->valueint;
  *height = cJSON_GetObjectItem(json_size, "Height")->valueint;

  *n_contours = cJSON_GetArraySize(json_contours);

  *contours = (POINT***)malloc(sizeof(POINT**) * (*n_contours));
  *contour_sizes = (int*)malloc(sizeof(int) * (*n_contours));

  *n_polygons = 0;

  cJSON *json_contour = NULL;
  cJSON_ArrayForEach(json_contour, json_contours)
  {
    int contour_size = cJSON_GetArraySize(json_contour);
    *n_polygons += contour_size;

    (*contour_sizes)[ctr1] = contour_size;
    (*contours)[ctr1] = (POINT**)malloc(sizeof(POINT*) * contour_size);

    ctr2 = 0;

    cJSON *json_polygon = NULL;
    cJSON_ArrayForEach(json_polygon, json_contour)
    {
      (*contours)[ctr1][ctr2] = (POINT*)malloc(sizeof(POINT) * cJSON_GetArraySize(json_polygon));
      ctr3 = 0;

      cJSON *json_point = NULL;
      cJSON_ArrayForEach(json_point, json_polygon)
      {
        (*contours)[ctr1][ctr2][ctr3].x = cJSON_GetObjectItem(json_point, "X")->valuedouble;
        (*contours)[ctr1][ctr2][ctr3].y = cJSON_GetObjectItem(json_point, "Y")->valuedouble;

        ctr3++;
      }

      ctr2++;
    }

    ctr1++;
  }

  *polygon_sizes = (int*)malloc(sizeof(int) * (*n_polygons));
  ctr1 = 0;

  cJSON_ArrayForEach(json_contour, json_contours)
  { 
    cJSON *json_polygon = NULL;
    cJSON_ArrayForEach(json_polygon, json_contour)
    {
      (*polygon_sizes)[ctr1++] = cJSON_GetArraySize(json_polygon);
    }
  }

  cJSON_Delete(json_root);

  *data = (double*)malloc(sizeof(double) * (*n_contours));
  srand(time(NULL));

#ifndef USE_CUSTOM_DATA
  for (ctr1 = 0; ctr1 < (*n_contours); ctr1++)
  {
    (*data)[ctr1] = (rand() % 100) + 1;
  }
#else
  int cpy_bytes = n_custom_data * sizeof(custom_data[0]);

  if (n_custom_data > (*n_contours))
    cpy_bytes = (*n_contours) * sizeof(custom_data[0]);

  memcpy((*data), custom_data, cpy_bytes);

  if (n_custom_data < (*n_contours))
  {
    for (ctr1 = n_custom_data; ctr1 < (*n_contours); ctr1++)
    {
      (*data)[ctr1] = (rand() % 100) + 1;
    }
  }
#endif
}

void read_sample_data_test()
{
  srand(time(NULL));
  target_area = (double*)malloc(sizeof(double) * n_reg);

  for (int i = 0; i < n_reg; i++)
  {
    target_area[i] = (rand() % 1001) + 1000;
  }

  return;

  FILE *data_file = NULL;

  if ((data_file = fopen("/home/alex/cartogram/go_cart_modified/sample_data/usa_contiguous_electors.csv", "r")) == NULL)
  {
    fprintf(stderr, "Sample data file could not be found.\n");
    exit(1);
  }

  char line[MAX_STRING_LENGTH];
  target_area = (double*)malloc(sizeof(double) * n_reg);
  int ctr = 0;

  while (fgets(line, MAX_STRING_LENGTH, data_file) != NULL)
  {
    double area = -1.0;

    // The "*" means the value in the format specifier will not be stored in a variable
    sscanf(line, "%*d%*[, ]%lf%*[, ]%*[ 0-9a-zA-Z]%*[, ]%*lf%*[, ]%*lf%*[, ]%*lf", &area);

    if (ctr >= n_reg)
    {
      fprintf(stderr, "There are more regions in the data file than the map file.\n");
      exit(1);
    }

    if (area >= 0)
    {
      target_area[ctr++] = area;
    }
  }

  fclose(data_file);
}