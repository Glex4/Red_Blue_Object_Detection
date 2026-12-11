#pragma once
#include <opencv2/core.hpp>
#include <vector>

namespace algorithm {


struct TargetRect {
    cv::Rect rect;
    double area;
};

class ContourDetection {
public:
    
    static cv::Mat getRedMask(const cv::Mat& hsv);

    
    static cv::Mat getBlueMask(const cv::Mat& hsv);

    
    static cv::Mat cleanMask(const cv::Mat& rawMask);

    
    static std::vector<TargetRect> findTargets(const cv::Mat& cleanMask);

    
    static void drawRectangles(cv::Mat& canvas, 
                               const std::vector<TargetRect>& targets, 
                               const cv::Scalar& color);
};

} 
