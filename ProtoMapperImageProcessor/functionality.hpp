#pragma once

#include <opencv2/opencv.hpp>
#include <cgen_api.h>
#include "opencvhelper.hpp"
#include "pmapper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
    //ZhangSuen.cpp
    void zhangSuen(const cv::InputArray source, cv::OutputArray dest, ArrayComparisonMode comparisonMode = ArrayComparisonMode::Auto);

    //ContourFinder.cpp
    std::tuple<Vector3D<CvPoint>, cv::Vec4i> getContours(const Vector1D<uchar>& imageData);

    //CartogramGenerator.cpp
    PointArray3D* getCartogram(Vector3D<CvPoint>& contours, Vector1D<double>& data, const cv::Vec4i& bbox);
}