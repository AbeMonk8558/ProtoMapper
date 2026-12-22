#pragma once

#include <opencv2/opencv.hpp>
#include "pmapper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
	/// <summary>
	/// Used to avoid the overhead of comparing two arrays by preemptively stating their relationship.
	/// </summary>
	enum class ArrayComparisonMode
	{
		Auto, Equal, Different
	};

    /// <summary>
    /// Used to determine whether arrays should be compared using basic on-off comparison or by exact value.
    /// </summary>
    enum class ComparisonType
    {
        Binary, Exact
    };

    //Helper.cpp

    ///	<summary>
    /// Check two OpenCV arrays for equality.
    ///	NOTE: This function has not yet been fully tested and may be prone to errors.
    ///	</summary>
    ///	<param name="arr1">The first array to be used in the comparison.</param>
    ///	<param name="arr2">The second array to be used in the comparison.</param>
    ///	<param name="comparisonType">Determines whether to use basic on-off comparison or compare the exact values.</param>
    /// <returns>A bool representing whether the arrays were equal.</returns>
    bool cvCompareArrays(cv::InputArray mat1, cv::InputArray mat2, ComparisonType comparisonType = ComparisonType::Exact);


    /// <summary>
    /// Adds together two OpenCV points containing two integers.
    /// </summary>
    /// <param name="point1">The first point to be added.</param>
    /// <param name="point2">The second point to be added.</param>
    /// <returns>The point which is the combination of the two points passed in.</returns>
    
    CvPoint cvPointAdd(const CvPoint& point1, const CvPoint& point2) noexcept;

    /// <summary>
    /// Subtracts an OpenCV point containing integers from another.
    /// </summary>
    /// <param name="point1">The point to be subtracted from.</param>
    /// <param name="point2">The point to be subtracted.</param>
    /// <returns>The point which is the difference of the two points passed in.</returns>
    CvPoint cvPointSubtract(const CvPoint& point1, const CvPoint& point2) noexcept;

    /// <summary>
    /// Takes the absolute value of an OpenCV point.
    /// </summary>
    /// <param name="point">The point to be used in an absolute value operation.</param>
    /// <returns>The absolute value of the point passed in.</returns>
    CvPoint cvPointAbs(const CvPoint& point) noexcept;

    /// <summary>
    /// Copies one OpenCV mat into another, including the dimensions and type of the source array.
    /// </summary>
    /// <param name="source">The mat to be copied.</param>
    /// <param name="dest">The destination of the copy.</param>
    void cvCopyMats(const cv::Mat& source, cv::Mat& dest);

    /// <summary>
    /// Copies one OpenCV mat into another, including the dimensions and type of the source array, while also assigning the destination into
    /// an OpenCV OutputArray which may be the output of a seperate function.
    /// </summary>
    /// <param name="source">The mat to be copied.</param>
    /// <param name="dest">The destination of the copy.</param>
    void cvCopyMats(const cv::Mat& source, cv::Mat& dest, cv::OutputArray funcOutput);

    /// <summary>
    /// Processes two OpenCV arrays by converting them to mats, comparing them, and copying the source to the destination if they
    /// are not equal.
    /// </summary>
    /// <param name="source">The source array, which is not to be modified.</param>
    /// <param name="dest">The destination array, which is to hold the output of a function.</param>
    /// <param name="comparisonMode">
    /// Preemptively state whether the two arrays are different or equal if you know the result in order to avoid the overhead of 
    /// comparing them.
    /// </param>
    /// <param name="comparisonType">Determines whether to use basic on-off comparison or compare the exact values.</param>
    /// <returns>A tuple containing the two mats that correspond to the arrays.</returns>
    std::tuple<const cv::Mat, cv::Mat> cvGetAndPreprocessMats(const cv::InputArray source, cv::OutputArray dest,
        ArrayComparisonMode comparisonMode = ArrayComparisonMode::Auto, ComparisonType comparisonType = ComparisonType::Exact);

    /// <summary>
    /// Processes an OpenCV array by converting it to a mat.
    /// </summary>
    /// <param name="source">The source array, which is not to be modified.</param>
    /// <returns>At mat corresponding to the array.</returns>
    const cv::Mat cvGetAndPreprocessMat(const cv::InputArray source);

    /// <summary>
    /// Checks whether two contours represented as arrays of points are touching at all.
    /// </summary>
    /// <param name="contour1">The first contour.</param>
    /// <param name="contour2">The second contour.</param>
    /// <param name="contour1IsOuter">A bool indicating whether the first contour is known to be the outer one.</param>
    /// <returns>A bool indicating whether the contours are touching.</returns>
    bool cvCheckContoursTouching(const Vector1D<CvPoint>& contour1, const Vector1D<CvPoint>& contour2, bool contour1IsOuter = false);

    /// <summary>
    /// Gets the bounding box encompassing all non-zero pixels in a binary image or 2D array of points.
    /// </summary>
    /// <param name="binaryImage">The image/array to extract the bounding box from.</param>
    /// <returns>The bounding box of the image in the form [minX, minY, maxX, maxY].</returns>
    cv::Vec4i cvGetOverallBBox(const cv::InputArrayOfArrays binaryImage);

    /// <summary>
    /// A wrapper of OpenCV's drawContours method, which will draw each seperate line in a different, random color.
    /// </summary>
    /// <param name="surface">The OpenCV array to draw the contours on.</param>
    /// <param name="contours">The contours of an image returned from a function such as OpenCV's findContours.</param>
    /// <param name="state">The state to be plugged in to the random number generator which is used to generate random colors.</param>
    void cvDrawContoursWithDistinction(cv::InputOutputArray surface, cv::InputArrayOfArrays contours, uint64 state = 12345);

    /// <summary>
    /// A wrapper of OpenCV's drawContours method, which will cycle through each contour line using OpenCV's namedWindow.
    /// </summary>
    /// <param name="surface">The OpenCV array to draw the contours on.</param>
    /// <param name="contours">The contours of an image returned from a function such as OpenCV's findContours.</param>
    /// <param name="windowFlag">The type of namedWindow to use.</param>
    /// <param name="exitKey">The key to press that will exit from the loop before all the contour lines have been looped over.</param>
    void cvCycleContours(cv::InputOutputArray surface, cv::InputArrayOfArrays contours, cv::WindowFlags windowFlag = cv::WindowFlags::WINDOW_AUTOSIZE,
        char exitKey = 'e');

    /// <summary>
    /// A wrapper of OpenCV's drawContours method, which will cycle through each contour line using OpenCV's namedWindow while drawing each
    /// contours bounding rectangle on a seperate image with the same size as the original.
    /// </summary>
    /// <param name="contourSurface">The OpenCV array to draw the contours on.</param>
    /// <param name="boundingBoxSurface">The OpenCV array to draw the bounding rectangles on.</param>
    /// <param name="contours">The contours of an image returned from a function such as OpenCV's findContours.</param>
    /// <param name="windowFlag">The type of namedWindow to use.</param>
    /// <param name="exitKey">The key to press that will exit from the loop before all the contour lines have been looped over.</param>
    void cvCycleContours(cv::InputOutputArray contourSurface, cv::InputArray boundingBoxSurface, cv::InputArrayOfArrays contours,
        cv::WindowFlags windowFlag = cv::WindowFlags::WINDOW_AUTOSIZE, char exitKey = 'e');
}