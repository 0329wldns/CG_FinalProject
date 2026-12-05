#include "pch.h"
#include "Objects/Camera.h"
#include "Managers/ShaderManager.h"
#include "Managers/TimeManager.h"
#include "Constants.h"

Camera::Camera(Vector3 _pos)
{
	setPos(_pos);
	at = _pos;
	at.z = 0.0f;
	oldAt = at;
}

Camera::Camera(Vector3 _pos, Vector3 _at)
	: at(_at)
	, oldAt(_at)
{
	setPos(_pos);
}

Camera::Camera(Vector3 _pos, Vector3 _at, float _fovy)
	: at(_at)
	, oldAt(_at)
	, fovy(_fovy)
	, oldFovy(_fovy)
{
	setPos(_pos);
}

Camera::Camera(Vector3 _pos, Vector3 _at, Vector3 _up)
	: at(_at)
	, oldAt(_at)
	, up(_up)
{
	setPos(_pos);
}

Camera::Camera(Vector3 _pos, Vector3 _at, Vector3 _up, bool _isOrthographic)
	: at(_at)
	, oldAt(_at)
	, up(_up)
	, isOrthographic(_isOrthographic)
{
	setPos(_pos);
}

void Camera::update()
{
	auto& shader = ShaderManager::getInstance();
	shader.useProgram("default");

	const float aspect = static_cast<float>(SCREEN_WIDTH) / SCREEN_HEIGHT;

	Vector3 myPos{ getPos() };

	if (target)
	{
		float dt{ TimeManager::getInstance().getDeltaTime() };

		at = target->getPos();

		if (useZoom)
		{
			fovy = glm::max(fovy - dt * 30.0f, 5.0f);
		}
	}

	viewMatrix = glm::lookAt(myPos, at, up);
	if (curCamera == this)
	{
		if (isOrthographic)
		{
			const float halfHeight = 120.0f;
			const float halfWidth = halfHeight * aspect;

			const Matrix4 projection = glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, 0.1f, VISIBLE_RANGE);

			shader.setMat4("default", "projection", projection);
			shader.setMat4("default", "view", viewMatrix);
		}
		else
		{
			shader.setMat4("default", "projection", glm::perspective(glm::radians(fovy), aspect, 0.1f, VISIBLE_RANGE));
			shader.setMat4("default", "view", viewMatrix);
		}
	}
}

void Camera::render() const
{
}

void Camera::setTarget(Object* _target, bool _useZoom)
{
	if (_target)
	{
		target = _target;
		oldAt = at;
		oldFovy = fovy;
		useZoom = _useZoom;
	}
	else
	{
		target = nullptr;
		at = oldAt;
		fovy = oldFovy;
		useZoom = false;
	}
}
