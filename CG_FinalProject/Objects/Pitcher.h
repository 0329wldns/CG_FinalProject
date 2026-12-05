#pragma once
#include "pch.h"
#include "Objects/Object.h"
#include "Objects/Ball.h"

class Pitcher : public Object
{
public:
	Pitcher();
	~Pitcher() override;

	void update() override;
	void render() const override;

private:
	// 공 궤적 정점 버퍼
	uint32_t trajectoryVAO{};
	uint32_t trajectoryVBO{};
	int trajectoryCount{};
	PITCH_TYPE pitchType{ PITCH_TYPE::STRAIGHT };
	Vector3 destination{};
	Vector3 midPos{};
	float deliveryTime{};
	bool aiming{};
	bool delivering{};
	bool releaseQueuedThisFrame{};
	//picther 모델링 추가
	void drawModel() const;
	void updateAI(const Vector3& startPos);
	float aiWaitTime{ 0.0f };
};
