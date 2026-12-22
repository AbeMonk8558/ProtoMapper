#include <cgen_api.h>

//typedef struct {
//	double x;
//	double y;
//} TESTPOINT;
//
//extern "C" __declspec(dllimport) int test_func_add(int a, int b);
//extern "C" __declspec(dllimport) unsigned long test_func_ptr(void* ptr_to_anything);
//extern "C" __declspec(dllimport) int test_func_access_ptr(TESTPOINT* ptr);

#include "pmapper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
	// TODO: Make data vector constant eventually - will likely require modifying the cgen library
	PointArray3D* getCartogram(Vector3D<CvPoint>& contours, Vector1D<double>& data, const cv::Vec4i& bbox)
	{
		double* c_data = &data[0];

		int n_contours = contours.size();
		int n_polygons = 0;

		int* contour_sizes = new int[n_contours];
		
		for (int i = 0; i < contours.size(); i++)
		{
			n_polygons += contours[i].size();
			contour_sizes[i] = contours[i].size();
		}

		// Cgen requires doubles, OpenCV requires ints - must cast
		POINT*** c_contours = new POINT**[n_contours];

		int* polygon_sizes = new int[n_polygons];

		int ctr = 0;
		for (int i = 0; i < contours.size(); i++)
		{
			c_contours[i] = new POINT*[contours[i].size()];

			for (int j = 0; j < contours[i].size(); j++)
			{
				c_contours[i][j] = new POINT[contours[i][j].size()];

				for (int k = 0; k < contours[i][j].size(); k++)
				{
					CvPoint point_i = contours[i][j][k];
					c_contours[i][j][k] = { static_cast<double>(point_i.x), static_cast<double>(point_i.y) };
				}

				polygon_sizes[ctr++] = contours[i][j].size();
			}
		}

		// TODO: The API may internally modify contour_sizes, polygon_sizes, and c_contours as they are used directly. This doesn't currently matter, but make note in case this prompts future issues.
		PointArray3D* cartogram = generate_cartogram(c_contours, n_contours, n_polygons, contour_sizes,
			polygon_sizes, bbox[2] + 1, bbox[3] + 1, c_data);

		delete[] contour_sizes;
		delete[] polygon_sizes;

		for (int i = 0; i < contours.size(); i++)
		{
			for (int j = 0; j < contours[i].size(); j++)
			{
				delete[] c_contours[i][j];
			}

			delete[] c_contours[i];
		}
		delete[] c_contours;

		return cartogram;
	}
}