#pragma once

#include <opencv2/opencv.hpp>
#include "pmapper.hpp"

#pragma managed

namespace Pmapper::External
{
	template <typename T>
	using Array3D = array<array<array<T>^>^>;

	template <typename T>
	using Array2D = array<array<T>^>;

	template <typename T>
	using Array1D = array<T>;

	public value struct ExtPoint
	{
	public:
		int X;
		int Y;

		ExtPoint(int x, int y) : X(x), Y(y) {}

		template <typename T>
		ExtPoint(const cv::Point_<T>& point) : X(static_cast<int>(point.x)), Y(static_cast<int>(point.y)) {}

		static ExtPoint operator - (ExtPoint self, ExtPoint other);
		static ExtPoint operator + (ExtPoint self, ExtPoint other);
	};

	public value struct ExtSize
	{
	public:
		int Width;
		int Height;

		ExtSize(int width, int height) : Width(width), Height(height) {}
		ExtSize(const cv::Size& size) : Width(size.width), Height(size.height) {}
	};

	public value struct ExtBBox
	{
		int MinX;
		int MinY;
		int MaxX;
		int MaxY;

		ExtBBox(int maxX, int maxY) : MinX(0), MinY(0), MaxX(maxX), MaxY(maxY) {};
		ExtBBox(int minX, int minY, int maxX, int maxY) : MinX(minX), MinY(minY), MaxX(maxX), MaxY(maxY) {};
		ExtBBox(int values[4]) : MinX(values[0]), MinY(values[1]), MaxX(values[2]), MaxY(values[3]) {};
		ExtBBox(cv::Vec4i values) : MinX(values[0]), MinY(values[1]), MaxX(values[2]), MaxY(values[3]) {};
	};
}