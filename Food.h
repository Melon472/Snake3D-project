#pragma once
#ifndef FOOD_H
#define FOOD_H

#include "Snake.h"

class Food {
public:
    Food(float range);
    void respawn();
    void draw() const;
    const Segment& getPosition() const;

private:
    Segment pos;
    float range;
};

#endif // FOOD_H