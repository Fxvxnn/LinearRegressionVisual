#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "geometry.h"


class LinearRegression {

    public:
        LinearRegression(int x1, int y1, int x2, int y2) : topLeft{Point(x1, y1)}, bottomRight{Point(x2, y2)} {}
        LinearRegression() {}

        void addPoint(Point &point);

        void drawPoint(SDL_Renderer *renderer, Point &p, int r);
        void draw(SDL_Renderer *renderer);

        void update();

    private:
        Point topLeft;
        Point bottomRight;

        float m=1.0f, n=0.0f;

        std::vector<Point> points;
};