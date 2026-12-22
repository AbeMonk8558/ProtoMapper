#include <opencv2/core/types_c.h>
#include "opencvhelper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
	//TODO: Method has not yet been fully tested and may be prone to errors.
	bool cvCompareArrays(const cv::InputArray arr1, const cv::InputArray arr2, ComparisonType comparisonType)
	{
		const cv::Mat mat1 = arr1.getMat(), mat2 = arr2.getMat();

		if (mat1.size != mat2.size)
			return false;
		
		if (mat1.type() != mat2.type())
			return false;

		cv::Mat diff(mat1.rows, mat1.cols, mat1.type());

		if (comparisonType == ComparisonType::Binary)
		{
			cv::bitwise_xor(mat1, mat2, diff);
		}
		else
		{
			cv::absdiff(mat1, mat2, diff);

			if (diff.channels() != 1)
				cv::cvtColor(diff, diff, cv::ColorConversionCodes::COLOR_BGR2GRAY);
		}

		if (cv::countNonZero(diff) > 0)
			return false;

		return true;
	}

	CvPoint cvPointAdd(const CvPoint& point1, const CvPoint& point2) noexcept
	{
		return CvPoint(point1.x + point2.x, point1.y + point2.y);
	}

	CvPoint cvPointSubtract(const CvPoint& point1, const CvPoint& point2) noexcept
	{
		return CvPoint(point1.x - point2.x, point1.y - point2.y);
	}

	CvPoint cvPointAbs(const CvPoint& point) noexcept
	{
		return CvPoint(abs(point.x), abs(point.y));
	}

	void cvCopyMats(const cv::Mat& source, cv::Mat& dest)
	{
		dest.create(source.rows, source.cols, source.type());
		source.copyTo(dest);
	}

	void cvCopyMats(const cv::Mat& source, cv::Mat& dest, cv::OutputArray funcOutput)
	{
		cvCopyMats(source, dest);
		funcOutput.assign(dest);
	}

	std::tuple<const cv::Mat, cv::Mat> cvGetAndPreprocessMats(const cv::InputArray source, cv::OutputArray dest,
		ArrayComparisonMode comparisonMode, ComparisonType comparisonType)
	{
		CV_Assert(!source.empty());
		if (comparisonMode == ArrayComparisonMode::Equal)
			CV_Assert(!dest.empty());
		
		cv::Mat input = source.getMat();
		cv::Mat output = dest.getMat();

		if (comparisonMode == ArrayComparisonMode::Different || (comparisonMode == ArrayComparisonMode::Auto && !cvCompareArrays(source, dest, comparisonType)))
		{
			cvCopyMats(input, output, dest);
		}

		return std::tuple<const cv::Mat, cv::Mat>{ std::move(input), std::move(output) };
	}

	const cv::Mat cvGetAndPreprocessMat(const cv::InputArray source)
	{
		CV_Assert(!source.empty());

		return source.getMat();
	}

	bool cvCheckContoursTouching(const Vector1D<CvPoint>& contour1, const Vector1D<CvPoint>& contour2, bool contour1IsOuter)
	{
		for (size_t i = 0; i < contour2.size(); i++)
		{
			char val1 = (char)cv::pointPolygonTest(contour1, contour2[i], false);

			if (val1 == 0)
				return true;

			if (i >= contour2.size() - 1)
				break;

			char val2 = (char)cv::pointPolygonTest(contour1, contour2[i + 1], false);

			// Since the contours aren't represented by every point, this checks whether a line specified by contour2 cross over contour1
			if ((val1 == 1 && val2 == -1) || (val1 == -1 && val2 == 1))
				return true;
		}

		return false;
	}

	cv::Vec4i cvGetOverallBBox(const cv::InputArray array)
	{	
		cv::Rect boundingRect = cv::boundingRect(array);
		
		return { boundingRect.x, boundingRect.y, boundingRect.width - 1, boundingRect.height - 1 };
	}

	void cvDrawContoursWithDistinction(cv::InputOutputArray surface, cv::InputArrayOfArrays contours, uint64 state)
	{
		cv::RNG rng(state);

		for (size_t i = 0; i < contours.total(); i++)
		{
			cv::Scalar color(rng.uniform(0, 256), rng.uniform(0, 256), rng.uniform(0, 256));
			cv::drawContours(surface, contours, i, color);
		}
	}

	void cvCycleContours(cv::InputOutputArray surface, cv::InputArrayOfArrays contours, cv::WindowFlags windowFlag, char exitKey)
	{
		std::string winName = "cvCycleContours";
		cv::namedWindow(winName, windowFlag);

		for (size_t i = 0; i < contours.total(); i++)
		{
			surface.setTo(0);
			cv::drawContours(surface, contours, i, cv::Scalar(255, 255, 255));

			cv::imshow(winName, surface);
			if (cv::waitKey(60000) == exitKey)
				break;
		}

		cv::destroyWindow(winName);
	}

	void cvCycleContours(cv::InputOutputArray contourSurface, cv::InputArray boundingBoxSurface, cv::InputArrayOfArrays contours, cv::WindowFlags windowFlag, char exitKey)
	{
		std::string winName1 = "cvCycleContours1";
		std::string winName2 = "cvCycleContours2";
		cv::namedWindow(winName1, windowFlag);
		cv::namedWindow(winName2, windowFlag);

		cv::Mat boundingBoxes(boundingBoxSurface.size(), boundingBoxSurface.type());

		for (size_t i = 0; i < contours.total(); i++)
		{
			boundingBoxSurface.copyTo(boundingBoxes);

			contourSurface.setTo(0);
			cv::drawContours(contourSurface, contours, i, cv::Scalar(255, 255, 255));

			cv::Rect boundingRect = cv::boundingRect(contourSurface);
			cv::rectangle(boundingBoxes, boundingRect, cv::Scalar(0, 0, 255));

			cv::imshow(winName2, boundingBoxes);
			cv::imshow(winName1, contourSurface);
			if (cv::waitKey(60000) == exitKey)
				break;
		}

		cv::destroyWindow(winName1);
		cv::destroyWindow(winName2);
	}
}