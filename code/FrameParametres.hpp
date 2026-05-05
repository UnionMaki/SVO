#pragma once
#include <iostream>
#include "MyOpenCV.hpp"

class FrameParametres {
private:
    friend class ProcessedVideo;
    int x = 300;
    int y = 300;
    int width = 2400;
    int height = 1800;
    int gap = 0;

public:
    std::pair<int, int> getScreenResolution(); 

    void SetPos();

    FrameParametres();

    int getWidth()  const { return width; }
    int getHeight() const { return height; }
    int getX()      const { return x; }
    int getY()      const { return y; }
    int getGap()    const { return gap; }
};