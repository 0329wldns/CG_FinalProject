#pragma once
#include "pch.h"
#include "Objects/Object.h"
#include "Constants.h"

class Camera : public Object
{
public:
	Camera(Vector3 _pos);
	Camera(Vector3 _pos, Vector3 _at);
	Camera(Vector3 _pos, Vector3 _at, float _fovy);
	Camera(Vector3 _pos, Vector3 _at, Vector3 _up);
	Camera(Vector3 _pos, Vector3 _at, Vector3 _up, bool _isOrthographic = false);
	Camera(bool _isAnimated);
	~Camera() = default;

	void update() override;
	void render() const override;

	void init();

	void useCamera() { curCamera = this; }	// 자신을 현재 카메라로 설정

	void setTarget(Object* _target, bool _useZoom = false);
	void setZoomIn(bool _zoomIn) { zoomIn = _zoomIn; }

	float getFovy() const { return fovy; }
	bool getIsOrthographic() const { return isOrthographic; }
	Matrix4 getViewMatrix() const { return viewMatrix; }
	static Camera* getCurCamera() { return curCamera; }

private:
	inline static Camera* curCamera{ nullptr };	// 현재 사용 중인 카메라

	Vector3 oldAt;
	Vector3 at;

	Vector3 up{ 0.0f, 1.0f, 0.0f };

	float oldFovy{ FOVY };
	float fovy{ FOVY };

	Matrix4 viewMatrix{ 1.0f };

	bool isOrthographic{ false };	// 직교 투영 여부

	Object* target{ nullptr };	// 카메라가 따라갈 대상 오브젝트
	bool zoomIn{ false };	// true: 줌인, false: 줌아웃
	float waitTime{ 0.0f };	// 타겟이 nullptr이 된 후 원래 위치로 돌아가기까지의 대기 시간
};