#include "app/color_mask_demo.h"
#include "algorithm/contour_detection.h"
#include "config/detection_config.h"

#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>

#include <iostream>
#include <filesystem>
#include <cmath>
#include <cstdio>

namespace fs = std::filesystem;

namespace app {

int ColorMaskDemo::processVideo(const std::string& inputPath, const std::string& outputDir) {
    
    cv::VideoCapture cap(inputPath);
    if (!cap.isOpened()) {
        std::cerr << "[错误] 无法打开输入视频: " << inputPath << std::endl;
        return 1;
    }

    int fps    = static_cast<int>(std::round(cap.get(cv::CAP_PROP_FPS)));
    int width  = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));

    std::error_code ec;
    fs::create_directories(outputDir, ec);

    std::string outVideoPath = outputDir + "/" + config::OUT_VIDEO_NAME;
    cv::VideoWriter writer(outVideoPath, cv::VideoWriter::fourcc('m', 'p', '4', 'v'), 
                           fps, cv::Size(width, height));
    if (!writer.isOpened()) {
        std::cerr << "[错误] 无法创建输出视频: " << outVideoPath << std::endl;
        return 2;
    }

    std::cout << "[信息] 开始处理视频，尺寸: " << width << "x" << height 
              << "，帧率: " << fps << "，总帧数: " << totalFrames << std::endl;

    cv::Mat frame, hsv;
    int frameCount = 0;
    int noTargetFrames = 0;
    long long totalRed = 0, totalBlue = 0;
    
    int numKeys = sizeof(config::KEYFRAME_RATIOS) / sizeof(double);
    std::vector<bool> keySaved(numKeys, false);

    
    while (cap.read(frame) && !frame.empty()) {
        cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

        cv::Mat redMask  = algorithm::ContourDetection::cleanMask(algorithm::ContourDetection::getRedMask(hsv));
        cv::Mat blueMask = algorithm::ContourDetection::cleanMask(algorithm::ContourDetection::getBlueMask(hsv));

        auto redTargets  = algorithm::ContourDetection::findTargets(redMask);
        auto blueTargets = algorithm::ContourDetection::findTargets(blueMask);

        algorithm::ContourDetection::drawRectangles(frame, redTargets,  cv::Scalar(0, 0, 255));
        algorithm::ContourDetection::drawRectangles(frame, blueTargets, cv::Scalar(255, 0, 0));

        totalRed  += redTargets.size();
        totalBlue += blueTargets.size();
        if (redTargets.empty() && blueTargets.empty()) noTargetFrames++;
        
        if (frameCount % 30 == 0) {
            std::cout << "[帧 " << frameCount << "] 红: " << redTargets.size() 
                      << " 个 | 蓝: " << blueTargets.size() << " 个" << std::endl;
        }

        
        for (int i = 0; i < numKeys; ++i) {
            if (!keySaved[i] && frameCount >= static_cast<int>(totalFrames * config::KEYFRAME_RATIOS[i])) {
                char kfName[256];
                std::snprintf(kfName, sizeof(kfName), "%s/keyframe_%02d_%05d.jpg", outputDir.c_str(), i, frameCount);
                cv::imwrite(kfName, frame);
                keySaved[i] = true;
            }
        }

        
        if (frameCount == static_cast<int>(totalFrames * 0.25)) {
            cv::imwrite(outputDir + "/" + config::RED_MASK_NAME, redMask);
            cv::imwrite(outputDir + "/" + config::BLUE_MASK_NAME, blueMask);
            std::cout << "[提示] 已保存红/蓝掩码样例。" << std::endl;
        }

        writer.write(frame);
        frameCount++;
    }

    cap.release();
    writer.release();

    if (frameCount == 0) {
        std::cerr << "[错误] 未能读取到任何有效帧。" << std::endl;
        return 3;
    }

    
    std::cout << "\n========== 视频处理完成 ==========\n"
              << "总处理帧数    : " << frameCount << "\n"
              << "无有效目标帧数: " << noTargetFrames << "\n"
              << "红色目标累计  : " << totalRed << " 个次\n"
              << "蓝色目标累计  : " << totalBlue << " 个次\n"
              << "输出视频路径  : " << outVideoPath << "\n"
              << "==================================" << std::endl;

    return 0;
}

} 