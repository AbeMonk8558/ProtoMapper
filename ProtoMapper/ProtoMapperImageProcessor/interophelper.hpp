#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <cgen_api.h>
#include "pmextern.hpp"
#include "pmapper.hpp"

#pragma managed

namespace Pmapper::External
{
	// TODO: All InteropHelper functions create copy - maybe eventually find way to avoid?

	template<typename T>
	Vector1D<T> managedArrayToUnmanagedVector(Array1D<T>^ managedArr)
	{
		Vector1D<T> unmanagedArr;
		unmanagedArr.reserve(managedArr->Length);

		for (size_t i = 0; i < managedArr->Length; i++)
		{
			unmanagedArr.push_back(managedArr[i]);
		}

		return unmanagedArr;
	}

	template <typename T>
	Array3D<ExtPoint>^ unmanaged3dPointVectorToManaged(const Vector3D<cv::Point_<T>>& unmanagedArr)
	{
		Array3D<ExtPoint>^ managedArr = gcnew Array3D<ExtPoint>(unmanagedArr.size());

		for (int i = 0; i < unmanagedArr.size(); i++)
		{
			managedArr[i] = gcnew Array2D<ExtPoint>(unmanagedArr[i].size());

			for (int j = 0; j < unmanagedArr[i].size(); j++)
			{
				managedArr[i][j] = gcnew Array1D<ExtPoint>(unmanagedArr[i][j].size());

				for (int k = 0; k < unmanagedArr[i][j].size(); k++)
				{
					managedArr[i][j][k] = ExtPoint(unmanagedArr[i][j][k]);
				}
			}
		}

		return managedArr;
	}

	template <typename T>
	Vector3D<cv::Point_<T>> managed3dPointArrayToUnmanagedVector(Array3D<ExtPoint>^ managedArr)
	{
		Vector3D<cv::Point_<T>> unmanagedArr;
		unmanagedArr.reserve(managedArr->Length);

		for (int i = 0; i < managedArr->Length; i++)
		{
			unmanagedArr.push_back(Vector2D<cv::Point_<T>>());
			unmanagedArr[i].reserve(managedArr[i]->Length);

			for (int j = 0; j < managedArr[i]->Length; j++)
			{
				unmanagedArr[i].push_back(Vector1D<cv::Point_<T>>());
				unmanagedArr[i][j].reserve(managedArr[i][j]->Length);

				for (int k = 0; k < managedArr[i][j]->Length; k++)
				{
					const ExtPoint% point = managedArr[i][j][k];
					
					unmanagedArr[i][j].push_back(cv::Point_<T>(static_cast<T>(point.X), static_cast<T>(point.Y)));
				}
			}
		}

		return unmanagedArr;
	}

	Array3D<ExtPoint>^ unmanaged3dPointCArrToManaged(PointArray3D* unmanagedObj)
	{
		Array3D<ExtPoint>^ managedArr = gcnew Array3D<ExtPoint>(unmanagedObj->size);

		for (int i = 0; i < unmanagedObj->size; i++)
		{
			managedArr[i] = gcnew Array2D<ExtPoint>(unmanagedObj->sizes2D[i]);

			for (int j = 0; j < unmanagedObj->sizes2D[i]; j++)
			{
				managedArr[i][j] = gcnew Array1D<ExtPoint>(unmanagedObj->sizes3D[i][j]);

				for (int k = 0; k < unmanagedObj->sizes3D[i][j]; k++)
				{
					POINT_I point = unmanagedObj->array[i][j][k];
					managedArr[i][j][k] = ExtPoint(point.x, point.y);
				}
			}
		}

		return managedArr;
	}

	// Used in old implementation. Delete later:
	//array<array<int>^>^ unmanaged2dIntVectorToManaged(const Vector2D<int>& unmanagedArr);

	//array<array<ExtPoint>^>^ unmanaged2dPointVectorToManaged(const Vector2D<CvPoint>& unmanagedArr);
}