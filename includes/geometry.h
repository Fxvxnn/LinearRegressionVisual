#pragma once
#include <cassert>
#include <vector>

class Point {
    
    public:
        template<typename... Args>
        Point(Args... args) : coords{static_cast<int>(args)...} {}

        int operator[](const int i) { assert(i>=0 && i<coords.size()); return coords[i];}
    private:
        std::vector<int> coords;
};