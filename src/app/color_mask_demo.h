#pragma once
#include <string>

namespace app {

class ColorMaskDemo {
public:
    ColorMaskDemo() = default;
    
    int processVideo(const std::string& inputPath, const std::string& outputDir);
};

} 
