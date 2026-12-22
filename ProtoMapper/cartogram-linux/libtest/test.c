#define USING_CJSON
//#define TESTING
#define OUTPUTTING

//#define WIN
#define LINUX

#ifdef LINUX
#define OUT_FILE ("/home/alex/cartogram/outputs/cartogram.json")
#endif
#ifdef WIN
#define OUT_FILE ("C:\\Users\\alexa\\Documents\\CodingProjects\\ProtoMapper\\Test\\CartogramOutputs\\cartogram.json")
#endif

#ifdef LINUX
#define SOURCE_DIR ("/home/alex/cartogram/sources/")
#endif
#ifdef WIN
#define SOURCE_DIR ("C:\\Users\\alexa\\Documents\\CodingProjects\\ProtoMapper\\Test\\CartogramSources\\")
#endif

#include <stdio.h>
#include <math.h>
#include "cgen.h"

#ifdef USING_CJSON
#include <cJSON.h>
#endif

#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH (1000)


#ifdef USING_CJSON
void read_test_contours(POINT ****contours, int *n_contours, int *n_polygons, int *width, int *height, int **contour_sizes,
  int **polygon_sizes, double **data, const char *file_name);
void output_test_cartogram(const PointArray3D *cartogram);
#endif

POINT ***contours = NULL;
int n_contours = 0;
int n_polygons = 0;
int *contour_sizes = NULL;
int *polygon_sizes = NULL;
int width = 0, height = 0;
double *data = NULL;

int main(int n_args, char **args)
{
    printf("Program entry...\n");

    if (n_args < 2)
    {
      fprintf(stderr, "An incorrect number of arguments were supplied. Terminating...\n");
      return EXIT_FAILURE;
    }

    printf("Initializing file_name variable...\n");
    const char *file_name = args[1];

    #ifdef TESTING
    printf("%s\n", args[0]);
    printf("%d\n", n_args);
    return EXIT_SUCCESS;
    #endif
    
    #ifdef USING_CJSON
    printf("Reading contours from JSON file...\n");
    read_test_contours(&contours, &n_contours, &n_polygons, &width, &height, &contour_sizes, &polygon_sizes, &data, file_name);
    #endif

    printf("Generating cartogram from libcgen...\n");
    PointArray3D *res = generate_cartogram(contours, n_contours, n_polygons, contour_sizes, polygon_sizes, width, height, data);

    #if defined(USING_CJSON) && defined(OUTPUTTING)
    printf("Outputting cartogram to JSON file...\n");
    output_test_cartogram(res);
    #endif

    printf("Printing the first point of the cartogram...\n");
    printf("First point: (%lf, %lf)\n", res->array[0][0][0].x, res->array[0][0][0].y);
}

#ifdef USING_CJSON
void read_test_contours(POINT ****contours, int *n_contours, int *n_polygons, int *width, int *height, int **contour_sizes,
  int **polygon_sizes, double **data, const char *file_name)
{
  FILE *contour_file;
  const char *file_dir = SOURCE_DIR;

  char *file_path = (char*)malloc(sizeof(char) * (strlen(file_dir) + strlen(file_name) + 1));
  strcpy(file_path, file_dir);
  strcat(file_path, file_name);
  
  if ((contour_file = fopen(file_path, "r")) == NULL)
  {
    fprintf(stderr, "Could not find the contour JSON file.\n");
    exit(1);
  }
  printf("*** Reading contours from %s ***\n", file_path);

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

  for (ctr1 = 0; ctr1 < (*n_contours); ctr1++)
  {
    (*data)[ctr1] = (rand() % 100) + 1;
  }

  printf("**********************DATA*********************\n");
  for (ctr1 = 0; ctr1 < (*n_contours); ctr1++)
  {
    printf("%d, ", (int)(*data)[ctr1]);
  }
  printf("\n************************************************\n");
}




void output_test_cartogram(const PointArray3D *cartogram)
{
  FILE *cartogram_file; 

  cJSON *json_root = cJSON_CreateObject();
  cJSON *json_contours = cJSON_AddArrayToObject(json_root, "Contours");

  for (int i = 0; i < cartogram->size; i++)
  {
    cJSON *json_contour = cJSON_CreateArray();
    cJSON_AddItemToArray(json_contours, json_contour);

    for (int j = 0; j < cartogram->sizes2D[i]; j++)
    {
      cJSON *json_polygon = cJSON_CreateArray();
      cJSON_AddItemToArray(json_contour, json_polygon);

      for (int k = 0; k < cartogram->sizes3D[i][j]; k++)
      {
        cJSON *json_point = cJSON_CreateObject();
        cJSON_AddItemToArray(json_polygon, json_point);

        cJSON_AddNumberToObject(json_point, "X", cartogram->array[i][j][k].x);
        cJSON_AddNumberToObject(json_point, "Y", cartogram->array[i][j][k].y);
      }
    }
  }

  cJSON *json_size = cJSON_CreateObject();
  cJSON_AddItemToObject(json_root, "Size", json_size);

  cJSON_AddNumberToObject(json_size, "Width", width);
  cJSON_AddNumberToObject(json_size, "Height", height);

  char *json_str = cJSON_Print(json_root);
  cJSON_Delete(json_root);

  if ((cartogram_file = fopen(OUT_FILE, "w")) == NULL)
  {
    fprintf(stderr, "The cartogram file could not be opened.\n");
    exit(1);
  }

  fprintf(cartogram_file, "%s", json_str);
  fflush(cartogram_file);

  fclose(cartogram_file);
  free(json_str);
}
#endif