#include "interophelper.hpp"

#pragma managed

namespace Pmapper::External
{
	//In header because its a template:
	/*template<typename T>
	Vector1D<T> managedArrayToUnmanagedVector(array<T>^ managedArr);*/

	//array<array<int>^>^ unmanaged2dIntVectorToManaged(const Vector2D<int>& unmanagedArr)
	//{
	//	array<array<int>^>^ managedArr = gcnew array<array<int>^>(unmanagedArr.size());

	//	for (size_t i = 0; i < unmanagedArr.size(); i++)
	//	{
	//		//// Acounts for clear() operations performed during contour filtration
	//		//if (unmanagedArr[i].size() < 1)
	//		//	continue;

	//		managedArr[i] = gcnew array<int>(unmanagedArr[i].size());

	//		for (size_t j = 0; j < unmanagedArr[i].size(); j++)
	//		{
	//			managedArr[i][j] = unmanagedArr[i][j];
	//		}
	//	}

	//	return managedArr;
	//}

	//array<array<ExtPoint>^>^ unmanaged2dPointVectorToManaged(const Vector2D<CvPoint>& unmanagedArr)
	//{
	//	array<array<ExtPoint>^>^ managedArr = gcnew array<array<ExtPoint>^>(unmanagedArr.size());

	//	for (size_t i = 0; i < unmanagedArr.size(); i++)
	//	{
	//		//// Accounts for clear() operations performed during contour filtration
	//		//if (unmanagedArr[i].size() < 1)
	//		//	continue;

	//		managedArr[i] = gcnew array<ExtPoint>(unmanagedArr[i].size());

	//		for (size_t j = 0; j < unmanagedArr[i].size(); j++)
	//		{
	//			managedArr[i][j] = ExtPoint(unmanagedArr[i][j]);
	//		}
	//	}

	//	return managedArr;
	//}
}