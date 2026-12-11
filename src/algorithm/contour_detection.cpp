#include "algorithm/contour_detection.h"
#include "config/detection_config.h"
#include <opencv2/imgproc.hpp>

namespace algorithm {

cv::Mat ContourDetection::getRedMask(const cv::Mat& hsv) {
    cv::Mat mask1, mask2, redMask;
    cv::inRange(hsv, config::RED_RANGE_1.lower, config::RED_RANGE_1.upper, mask1);
    cv::inRange(hsv, config::RED_RANGE_2.lower, config::RED_RANGE_2.upper, mask2);
    cv::bitwise_or(mask1, mask2, redMask);
    return redMask;
}

cv::Mat ContourDetection::getBlueMask(const cv::Mat& hsv) {
    cv::Mat blueMask;
    cv::inRange(hsv, config::BLUE_RANGE.lower, config::BLUE_RANGE.upper, blueMask);
    return blueMask;
}

cv::Mat ContourDetection::cleanMask(const cv::Mat& rawMask) {
    cv::Mat kOpen  = cv::getStructuringElement(cv::MORPH_ELLIPSE, 
                      cv::Size(config::MORPH_KERNEL_SIZE, config::MORPH_KERNEL_SIZE));
    cv::Mat kClose = cv::getStructuringElement(cv::MORPH_ELLIPSE, 
                      cv::Size(config::MORPH_CLOSE_SIZE, config::MORPH_CLOSE_SIZE));

    cv::Mat cleaned;
    cv::morphologyEx(rawMask, cleaned, cv::MORPH_OPEN,  kOpen);
    cv::morphologyEx(cleaned, cleaned, cv::MORPH_CLOSE, kClose);
    return cleaned;
}

std::vector<TargetRect> ContourDetection::findTargets(const cv::Mat& cleanMask) {
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(cleanMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<TargetRect> targets;
    for (const auto& c : contours) {
        double area = cv::contourArea(c);
        if (area < config::MIN_CONTOUR_AREA) continue;
        targets.push_back({ cv::boundingRect(c), area });
    }
    return targets;
}

void ContourDetection::drawRectangles(cv::Mat& canvas, 
                                      const std::vector<TargetRect>& targets, 
                                      const cv::Scalar& color) {
    for (const auto& t : targets) {
        cv::rectangle(canvas, t.rect, color, config::RECT_THICKNESS);
    }
}

} 