#pragma once

#include <opencv2/opencv.hpp>

// Used for testing - define when program should output as EXE application
//#define CONSOLE_APP
// Only use for testing, otherwise keep on unmanaged; allows for debugging of otherwise undebuggable sections
#define RUNTIME_TYPE managed

#pragma RUNTIME_TYPE

namespace Pmapper
{
	template <typename T>
	using Vector1D = std::vector<T>;

	template <typename T>
	using Vector2D = std::vector<std::vector<T>>;

	template <typename T>
	using Vector3D = std::vector<std::vector<std::vector<T>>>;

	// The point numeric type the application should use (Point2f means float)
	using CvPoint = cv::Point;
}