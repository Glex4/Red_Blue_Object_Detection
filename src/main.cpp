#include <iostream>
#include "app/color_mask_demo.h"

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "用法: " << argv[0] << " <输入视频路径> <输出目录>\n"
                  << "示例: ./build/color_mask_demo input/final_assessment_red_blue.mp4 result" << std::endl;
        return -1;
    }

    std::string inputVideo = argv[1];
    std::string outputDir  = argv[2];

    app::ColorMaskDemo demo;
    int ret = demo.processVideo(inputVideo, outputDir);

    if (ret != 0) {
        std::cerr << "[退出] 程序异常结束，代码: " << ret << std::endl;
    } else {
        std::cout << "[退出] 程序正常结束。" << std::endl;
    }

    return ret;
}