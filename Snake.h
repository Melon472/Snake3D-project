#ifndef SNAKE_H
#define SNAKE_H

#include <deque>

struct Segment { float x, y, z; };

class Snake {
public:
    Snake();
    void move();
    void grow();
    void draw() const;
    bool checkSelfCollision() const;

    void  setDirection(float dx, float dy, float dz);
    const Segment& getHead() const;

private:
    std::deque<Segment> body;
    float dirX, dirY, dirZ;
    int   pendingGrowth;
};

#endif // SNAKE_H