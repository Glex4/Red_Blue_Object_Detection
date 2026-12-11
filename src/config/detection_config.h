#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace config {


struct HsvRange {
    cv::Scalar lower;
    cv::Scalar upper;
};


const HsvRange RED_RANGE_1 { cv::Scalar(0, 90, 70),  cv::Scalar(10,  255, 255) };
const HsvRange RED_RANGE_2 { cv::Scalar(170,90,70),  cv::Scalar(179, 255, 255) };

const HsvRange BLUE_RANGE   { cv::Scalar(110,130,70), cv::Scalar(145,255, 150) };

const int    MORPH_KERNEL_SIZE = 7;     
const int    MORPH_CLOSE_SIZE  = 30;   
const double MIN_CONTOUR_AREA  = 5000.0;  

const int         RECT_THICKNESS = 3;
const std::string OUT_VIDEO_NAME = "red_blue_annotated.mp4";
const std::string RED_MASK_NAME  = "red_mask_sample.png";
const std::string BLUE_MASK_NAME = "blue_mask_sample.png";

const double KEYFRAME_RATIOS[] = { 0.05, 0.25, 0.50, 0.75, 0.95 };

} 