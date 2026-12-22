#include "functionality.hpp"
#include "interophelper.hpp"
#include "pmextern.hpp"

#pragma managed

using namespace System;

namespace Pmapper::External
{
	public ref class PMExtern
	{
	public:
		static ValueTuple<Array3D<ExtPoint>^, ExtBBox> GetContours(Array1D<uchar>^ imageData)
		{
			auto [contours, size] = getContours(managedArrayToUnmanagedVector(imageData));

			return ValueTuple<Array3D<ExtPoint>^, ExtBBox>(unmanaged3dPointVectorToManaged(contours), ExtBBox(size));
		}

		static ValueTuple<Array3D<ExtPoint>^, ExtBBox> GetCartogram(Array3D<ExtPoint>^ contours, Array1D<double>^ data, ExtBBox bBox)
		{
			Vector3D<CvPoint> contoursVec = managed3dPointArrayToUnmanagedVector<int>(contours);

			pin_ptr<double> dataPin = &data[0];
			double* dataPtr = dataPin;
			Vector1D<double> dataVec(dataPtr, dataPtr + data->Length);

			PointArray3D* cartogram = getCartogram(contoursVec, dataVec, { bBox.MinX, bBox.MinY, bBox.MaxX, bBox.MaxY });

			Array3D<ExtPoint>^ res = unmanaged3dPointCArrToManaged(cartogram);
			ExtBBox cartBBox = ExtBBox(cartogram->bBox); // Bbox: [minX, minY, maxX, maxY]

			free_PointArray3D(cartogram); // PointArray3D's are C allocated objects -- this tells the API, which has control, to free them

			return ValueTuple<Array3D<ExtPoint>^, ExtBBox>(res, cartBBox);
		}
	};

	ExtPoint ExtPoint::operator - (ExtPoint self, ExtPoint other)
	{
		return ExtPoint(self.X - other.X, self.Y - other.Y);
	}

	ExtPoint ExtPoint::operator + (ExtPoint self, ExtPoint other)
	{
		return ExtPoint(self.X + other.X, self.Y + other.Y);
	}
}

#ifdef CONSOLE_APP

using namespace Pmapper::External;
using namespace Pmapper;

int main()
{
	Array1D<uchar>^ imdat = gcnew Array1D<uchar> { 5 };
	auto [conts, size] = PMExtern::GetContours(imdat);
}

#endif