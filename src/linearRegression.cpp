#include "linearRegression.h"
#include "SDL3/SDL.h"
#include <iostream>

constexpr int RADIUS = 10;
constexpr float alpha = 1e-7;

void LinearRegression::drawPoint(SDL_Renderer *renderer, Point &p, int r) {
    for (int x=p[0]-r; x<=p[0]+r; x++) {
        for (int y=p[1]-r; y<=p[1]+r; y++) {
            if ((x-p[0])*(x-p[0]) + (y-p[1])*(y-p[1]) <= r*r) {
                SDL_RenderPoint(renderer,
                                x+(topLeft[0]+bottomRight[0])/2,
                                -y+(topLeft[1]+bottomRight[1])/2
                            );
            }
        }
    }
}

void LinearRegression::addPoint(Point &point) {
    points.push_back(Point(
        point[0]-(topLeft[0]+bottomRight[0])/2,
        -point[1]+(topLeft[1]+bottomRight[1])/2
    ));
}

void LinearRegression::draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_RenderLine(renderer, topLeft[0], (bottomRight[1]-topLeft[1])/2.0, bottomRight[0], (bottomRight[1]-topLeft[1])/2.0);
    SDL_RenderLine(renderer, (bottomRight[0]-topLeft[0])/2.0, topLeft[1], (bottomRight[0]-topLeft[0])/2.0, bottomRight[1]);

    for (Point p : points) {
        drawPoint(renderer, p, RADIUS);
    }

    float x0 = -(topLeft[0]+bottomRight[0]);
    float y0 = m*x0+n;
    float x1 = (topLeft[0]+bottomRight[0]);
    float y1 = m*x1+n;

    SDL_RenderLine(renderer, 
                    x0+(topLeft[0]+bottomRight[0])/2, -y0+(topLeft[1]+bottomRight[1])/2,
                    x1+(topLeft[0]+bottomRight[0])/2, -y1+(topLeft[1]+bottomRight[1])/2
    );

}

void LinearRegression::update() {
    if (points.size() == 0) return;
    float dm = 0.0;
    float dn = 0.0;
    for (Point &p : points) {
        float yDif = m*p[0]+n-p[1];
        dm += yDif * p[0];
        dn += yDif;
    }
    dm *= 1.0f/points.size();
    dn *= 1.0f/points.size();

    m -= alpha * dm;
    n -= dn;
}