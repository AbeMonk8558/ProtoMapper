#include "pmextern.hpp" // TODO: remove when done testing - just here for CONSOLE_APP macro
#include "functionality.hpp"
#include "pmapper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
    // Set to 2 such that the algorithm doesn't consider the "box" contours drawn around the edge
    constexpr int contourStartIdx = 2;

    Vector1D<int> groupContoursWithHoles(Vector2D<CvPoint> & contours, 
        Vector3D<CvPoint>& contoursWithHoles, const Vector1D<cv::Vec4i>& hierarchy, int idx = 0, bool isRoot = true)
    {
        Vector1D<int> nextHoles { idx }; // The holes of this contour's parent (indexes in contours)
        Vector1D<int> childResult; // The holes of the current contour (indexes in contours)

        bool gettingRemoved = false; // Is it an unnecessary parent contour?
        bool hasChild = false; // Does it have any children?

        if (hierarchy[idx][2] > -1)
        {
            hasChild = true;

            // Recursively calling on child to retrieve the holes of this contour
            childResult = groupContoursWithHoles(contours, contoursWithHoles, hierarchy, hierarchy[idx][2], false);

            // Is this contour touching its child? If so, it is not needed and should be removed. The child should take its place.
            if (cvCheckContoursTouching(contours[idx], contours[childResult[0]]))
            {
                gettingRemoved = true;

                nextHoles = std::move(childResult);
            }
        }

        if (!gettingRemoved)
        {
            contoursWithHoles.push_back(Vector2D<CvPoint>());
            contoursWithHoles[contoursWithHoles.size() - 1].reserve(1 + (hasChild ? childResult.size() : 0));

            // If its a root element, then nobody above it needs its info and it can be move constructed.
            // Otherwise, it will be needed by a parent and we need to copy construct it for now.
            if (isRoot)
                contoursWithHoles[contoursWithHoles.size() - 1].push_back(std::move(contours[idx]));
            else
                contoursWithHoles[contoursWithHoles.size() - 1].push_back(contours[idx]);

            if (hasChild)
            {
                // All remaining children are enclaves of the following territory, so add them
                for (int holeContourIdx : childResult)
                    contoursWithHoles[contoursWithHoles.size() - 1].push_back(std::move(contours[holeContourIdx]));
            }
        }

        // Does this contour have a neighbor?
        if (hierarchy[idx][0] > -1)
        {
            // Perform the same operation on this contour's neighbor
            Vector1D<int> neighborResult = groupContoursWithHoles(contours, contoursWithHoles, hierarchy, hierarchy[idx][0], isRoot);

            /* Populate this contour's return value with that of its later neighbors, as all neighbors are also children of 
               this contour's parent. */
            nextHoles.reserve(1 + neighborResult.size());
            nextHoles.insert(nextHoles.end(), neighborResult.begin(), neighborResult.end());
        }

        return nextHoles;
    }

    std::tuple<Vector3D<CvPoint>, cv::Vec4i> getContoursAsVector(const cv::InputArray source)
    {
        CV_Assert(source.type() == CV_8U);

        const cv::Mat input = cvGetAndPreprocessMat(source);

        cv::Mat inputWithRect = input.clone();

        // Draws a border around the image to ensure that segments extending "out of the image" are fully enclosed
        cv::rectangle(inputWithRect, cv::Rect(CvPoint(0, 0), source.size()), 255);

        Vector2D<CvPoint> contours; // findContours must take integer point
        Vector1D<cv::Vec4i> hierarchy; // Structure: [Next, Previous, First_Child, Parent]
        /* Loads the contours of the image found previously into an array-like data structure. 
           The hierarchy represents the data structures as being nested within each other -- which is inside which? (requires RETR_TREE). */
        cv::findContours(inputWithRect, contours, hierarchy, cv::RetrievalModes::RETR_TREE, cv::ContourApproximationModes::CHAIN_APPROX_SIMPLE);

        for (Vector1D<CvPoint>& contour : contours)
        {
            // Contours are polygons - they start and end in the same location (this helps with GeoJson operations in the web API)
            contour.push_back(contour[0]);
        }

        // Get the bounding box of the input image before rectangle is drawn
        cv::Vec4i boundingBox = cvGetOverallBBox(input);

        /* Represent each contour as a GeoJson-like polygon in order to properly represent enclaves.
           Also removes any unnecessary parent contours that overlap/touch one of their children. */
        Vector3D<CvPoint> contoursWithHoles;
        groupContoursWithHoles(contours, contoursWithHoles, hierarchy, contourStartIdx);

        return { std::move(contoursWithHoles), std::move(boundingBox) };
    }

    void getImageWithContours(const cv::InputArray source, cv::OutputArray dest, ArrayComparisonMode comparisonMode = ArrayComparisonMode::Auto)
    {
        auto [input, output] = cvGetAndPreprocessMats(source, dest, comparisonMode);

        if (output.type() != CV_8U)
        {
            cv::cvtColor(output, output, cv::ColorConversionCodes::COLOR_BGR2GRAY, 1);
            dest.assign(output); // cvtColor always changes image data location
        }

        /* The image is blurred to remove noise which may interfere with the edge-finding operation.
           The result is a slightly blurred image. The kernel size may be experimented with. */
        cv::GaussianBlur(output, output, cv::Size(5, 5), 1);

        /* The image is run through a well-known edge-finding algorithm.
           The result is a binary image containing only the outlines, or contours, of the blurred image.
           The thresholds may be experimented with:
           -- Below threshold = not considered
           -- Between threshold = might be a contour
           -- Above threshold = definitely a contour */
        cv::Canny(output, output, 15, 30);

        /* Closes up small gaps in the contour image.
           The size of the morphology kernel may be experimented with. */
        cv::Mat morphologyKernel = cv::getStructuringElement(cv::MorphShapes::MORPH_RECT, cv::Size(5, 5));
        cv::morphologyEx(output, output, cv::MorphTypes::MORPH_CLOSE, morphologyKernel);

        /* Uses a standard thinning algorithm to convert the 2-plus-pixel-thick lines that result from the closing operation
           into 1 pixel thick lines. This is not part of OpenCV, and is instead self-implemented to work with OpenCV data structures
           using this site as a reference: https://rosettacode.org/wiki/Zhang-Suen_thinning_algorithm */
        zhangSuen(output, output, ArrayComparisonMode::Equal);
    }

    std::tuple<Vector3D<CvPoint>, cv::Vec4i> getContours(const Vector1D<uchar>& imageData)
    {
#ifdef CONSOLE_APP
        cv::Mat imageGray = cv::imread("C:\\Users\\alexa\\Documents\\CodingProjects\\ProtoMapper.old\\Test\\JS\\RasterImages\\usa_map.png", 
            cv::ImreadModes::IMREAD_GRAYSCALE);
#else
        cv::Mat imageGray = cv::imdecode(imageData, cv::ImreadModes::IMREAD_GRAYSCALE);
#endif
        
        cv::Mat imageContours;
        getImageWithContours(imageGray, imageContours, ArrayComparisonMode::Different);

        return getContoursAsVector(imageContours);
    }
}