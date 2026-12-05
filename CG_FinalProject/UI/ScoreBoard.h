#pragma once
#include "Objects/Object.h"
#include "Constants.h"

class ScoreBoard : public Object
{
public:
    void update() override;
    void render() const override;

private:
    GAME_STATE previousState{ GAME_STATE::READY };
    float pitchNoticeTime{ 0.0f };
};
