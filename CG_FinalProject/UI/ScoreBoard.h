#pragma once
#include "Objects/Object.h"

class ScoreBoard : public Object
{
public:
    void update() override {}
    void render() const override;
};
