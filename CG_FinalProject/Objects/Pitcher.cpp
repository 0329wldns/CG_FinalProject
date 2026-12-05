#include "pch.h"
#include "Objects/Pitcher.h"
#include "Constants.h"
#include "Managers/KeyManager.h"
#include "Managers/SceneManager.h"
#include "Managers/TimeManager.h"
#include "Scenes/Scene_Start.h"
#include "UI/MousePointer.h"
#include "EventFunc.h"
#include "Managers/ShaderManager.h"
#include "Managers/MeshManager.h"
#include "Managers/GameManager.h"

namespace
{
constexpr float releaseTime = 1.30f;
constexpr float finishTime = 2.16f;
constexpr float deliveryEnd = 2.95f;
constexpr float shoulderOffset = .22f;
const Vector3 moundOffset{ 0.0f, 0.25f, 0.0f };
const Vector3 ballInHandOffset{ 0.0f, 0.035f, 0.04f };

// 좌표는 마운드 기준이며 +Z가 홈 방향이다.
enum Joint { Hip, Chest, RightElbow, RightHand, LeftElbow, LeftHand,
    RightKnee, RightFoot, LeftKnee, LeftFoot, JointCount };
using Pose = std::array<Vector3, JointCount>;
// The renderer mirrors this rig. RightHand is the captured left (throwing) hand.
enum Channel { Root, Spine, Shoulders, Pelvis, ThrowUpper, ThrowLower,
    GloveUpper, GloveLower, RearThigh, RearShin, LeadThigh, LeadShin, ChannelCount };
using Frame = std::array<Vector3, ChannelCount>;
const Frame motion[] = {
#include "RyuMotion.inl"
};

struct PoseSample {
    Pose joints;
    Vector3 shoulders;
    Vector3 pelvis;
};

PoseSample samplePose(float time)
{
    constexpr float releaseFrame = 318 - 205;
    constexpr float last = static_cast<float>(std::size(motion) - 1);
    // Gradually accelerate through the leg lift, then ease out of the follow-through.
    const float windup = glm::clamp(time / releaseTime, 0.0f, 1.0f);
    const float follow = glm::clamp((time - releaseTime) / (finishTime - releaseTime), 0.0f, 1.0f);
    const float frame = releaseFrame * windup * (.55f + .45f * windup)
        + (last - releaseFrame) * follow * (1.18f - .18f * follow);
    const size_t i = static_cast<size_t>(frame);
    const size_t next = i + 1 < std::size(motion) ? i + 1 : i;
    // The clip ends after the follow-through. Blend back to the captured set pose.
    const float reset = glm::smoothstep(finishTime, deliveryEnd, time);
    Frame d{};
    for (size_t j = 0; j < d.size(); ++j)
    {
        // Keep the fast throwing arm sharp while damping single-camera tracking jitter.
        const size_t radius = (j == ThrowUpper || j == ThrowLower) ? 2 : 4;
        const auto filtered = [&](size_t center) {
            Vector3 sum{ 0.0f };
            float total = 0.0f;
            const size_t start = center > radius ? center - radius : 0;
            for (size_t k = start; k <= center + radius && k < std::size(motion); ++k)
            {
                const float weight = float(radius + 1) - glm::abs(float(k) - float(center));
                sum += motion[k][j] * weight;
                total += weight;
            }
            return sum / total;
        };
        const Vector3 v = glm::mix(filtered(i), filtered(next), frame - float(i));
        d[j] = glm::mix(v, filtered(0), reset);
        if (j != Root)
            d[j] = glm::normalize(d[j]);
    }

    // Rebuild both chains from unit directions so interpolation preserves limb lengths.
    Pose p{};
    p[Hip] = d[Root];
    p[Chest] = p[Hip] + .47f * d[Spine];
    p[RightElbow] = p[Chest] - shoulderOffset * d[Shoulders] + .28f * d[ThrowUpper];
    p[RightHand] = p[RightElbow] + .34f * d[ThrowLower];
    p[LeftElbow] = p[Chest] + shoulderOffset * d[Shoulders] + .28f * d[GloveUpper];
    p[LeftHand] = p[LeftElbow] + .34f * d[GloveLower];
    const Vector3 base = p[Hip] - Vector3{ 0,.04f,0 };
    p[RightKnee] = base - .10f * d[Pelvis] + .44f * d[RearThigh];
    p[RightFoot] = p[RightKnee] + .44f * d[RearShin];
    p[LeftKnee] = base + .10f * d[Pelvis] + .44f * d[LeadThigh];
    p[LeftFoot] = p[LeftKnee] + .44f * d[LeadShin];
    const float offset = .05f - glm::min(p[RightFoot].y, p[LeftFoot].y);
    for (auto& joint : p)
        joint.y += offset;
    return { p, d[Shoulders], d[Pelvis] };
}
}

Pitcher::Pitcher()
{
    setPos(Vector3(0.0f, 0.0f, MOUND_Z));
}

Pitcher::~Pitcher()
{
    glDeleteVertexArrays(1, &trajectoryVAO);
    glDeleteBuffers(1, &trajectoryVBO);
}

void Pitcher::update()
{
    releaseQueuedThisFrame = false;
    const Vector3 startPos = getPos() + moundOffset
        + (samplePose(releaseTime).joints[RightHand] + ballInHandOffset) * Vector3{ -1,1,1 };

    if (delivering)
    {
        const float previousTime = deliveryTime;
        deliveryTime += TimeManager::getInstance().getDeltaTime();
        if (previousTime < releaseTime && deliveryTime >= releaseTime)
        {
            // 생성 이벤트가 반영되기 전 한 프레임만 릴리스 위치에 공을 그린다.
            releaseQueuedThisFrame = true;

            float speed = realDist(gen) * 25.0f + 90.0f;

            createObject(new Ball(speed, destination, midPos, pitchType, startPos), OBJECT_GROUP::BALL);
        }
        if (deliveryTime >= deliveryEnd)
        {
            delivering = false;
            deliveryTime = deliveryEnd;
        }
        return;
    }

    // 마지막 키프레임은 시작 자세와 일치한다.
    if (deliveryTime >= deliveryEnd)
        deliveryTime = 0.0f;

	auto& game = GameManager::getInstance(); // 투수 ai추가

    if (game.getGameMode() == GAME_MODE::BATTER) 
    {
        updateAI(startPos);
        return;
    }

	if (game.getGameState() != GAME_STATE::READY) // 게임상태가 ready가 아니면 투구를 시작하지 않는다.
        return;

    auto& keys = KeyManager::getInstance();
    auto* scene = static_cast<Scene_Start*>(SceneManager::getInstance().getCurScene());
    if (keys.getKeyState(KEY::NUM1) == KEY_STATE::TAP) pitchType = PITCH_TYPE::STRAIGHT;
    if (keys.getKeyState(KEY::NUM2) == KEY_STATE::TAP) pitchType = PITCH_TYPE::CURVE;
    if (keys.getKeyState(KEY::NUM3) == KEY_STATE::TAP) pitchType = PITCH_TYPE::SLIDER;

    const auto mouse = keys.getKeyState(KEY::MOUSE_L);
    if (mouse == KEY_STATE::TAP)
    {
        deliveryTime = 0.0f;
        destination = scene->getWorldMousePos();
        createUI(new MousePointer(keys.getMousePos()), UI_GROUP::MOUSE_POINTER);
        aiming = true;
    }
    if (aiming && (mouse == KEY_STATE::TAP || mouse == KEY_STATE::HOLD))
    {
        const Vector3 midpoint = (startPos + destination) * 0.5f;
        midPos = mouse == KEY_STATE::HOLD ? scene->getWorldMousePos() : midpoint;
        midPos.z = midpoint.z;
        if (pitchType == PITCH_TYPE::CURVE)
        {
            midPos.y = glm::clamp(midPos.y, midpoint.y, glm::max(midpoint.y, 1.5f));
            midPos.x = midpoint.x;
        }
        else if (pitchType == PITCH_TYPE::SLIDER)
        {
            midPos.x = glm::clamp(midPos.x, -0.5f, 0.5f);
            midPos.y = midpoint.y;
        }

        const Vector3 control = 2.0f * midPos - midpoint;
        std::array<Vector3, 51> vertices;
        for (size_t i = 0; i < vertices.size(); ++i)
        {
            const float t = static_cast<float>(i) / (vertices.size() - 1);
            const float u = 1.0f - t;
            vertices[i] = pitchType == PITCH_TYPE::STRAIGHT
                ? glm::mix(startPos, destination, t)
                : u * u * startPos + 2.0f * u * t * control + t * t * destination;
        }

        if (!trajectoryVAO) glGenVertexArrays(1, &trajectoryVAO);
        if (!trajectoryVBO) glGenBuffers(1, &trajectoryVBO);
        glBindVertexArray(trajectoryVAO);
        glBindBuffer(GL_ARRAY_BUFFER, trajectoryVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices.data(), GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vector3), nullptr);
        glEnableVertexAttribArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        trajectoryCount = static_cast<int>(vertices.size());
    }
    if (aiming && mouse == KEY_STATE::AWAY)
    {
        aiming = false;

        if(!GameManager::getInstance().startPitch())
            return;

        delivering = true;
        deliveryTime = 0.0f;
    }
}

//ai 추가
void Pitcher::updateAI(const Vector3& startPos)
{
    auto& game = GameManager::getInstance();

	if (game.getGameState() != GAME_STATE::READY) // 게임상태가 ready가 아니면 투구를 시작하지 않는다.
    {
        aiWaitTime = 0.0f;
        return;
    }

	aiWaitTime += TimeManager::getInstance().getDeltaTime(); // aiWaitTime를 증가시킨다.

	if (aiWaitTime < 1.5f) // 1.5초 동안 대기 후 투구를 시작한다.
        return;

    aiWaitTime = 0.0f;

    const bool hard = game.getDifficulty() == DIFFICULTY::HARD;

    // EASY는 직구, HARD는 직구 50%, 커브와 슬라이더 각각 25%.
    pitchType = PITCH_TYPE::STRAIGHT;
    if (hard)
    {
        const float choice = realDist(gen);
        if (choice < 0.5f)
            pitchType = PITCH_TYPE::STRAIGHT;
        else if (choice < 0.75f)
            pitchType = PITCH_TYPE::CURVE;
        else
            pitchType = PITCH_TYPE::SLIDER;
    }

    // 기본 목표는 스트라이크존 내부에서 선택한다.
	const float halfWidth = STRIKE_ZONE::WIDTH * 0.5f;
	const float halfHeight = STRIKE_ZONE::HEIGHT * 0.5f;
	destination = STRIKE_ZONE::CENTER;
	destination.x += (realDist(gen) * 2.0f - 1.0f) * halfWidth;
	destination.y += (realDist(gen) * 2.0f - 1.0f) * halfHeight;
    // HARD는 30% 확률로 존 경계에서 6~14cm 벗어난 볼을 던진다.
    if (hard && realDist(gen) < 0.3f)
    {
        const float side = realDist(gen) < 0.5f ? -1.0f : 1.0f;
        const float outside = 0.06f + realDist(gen) * 0.08f;
        if (realDist(gen) < 0.5f)
            destination.x = STRIKE_ZONE::CENTER.x + side * (halfWidth + outside);
        else
            destination.y = STRIKE_ZONE::CENTER.y + side * (halfHeight + outside);
    }

    // 공이 경로의 중간에서 통과할 위치를 조절해 변화구를 만든다.
    midPos = (startPos + destination) * 0.5f;
    if (pitchType == PITCH_TYPE::CURVE)
        midPos.y += 0.4f + realDist(gen) * 0.4f;
    else if (pitchType == PITCH_TYPE::SLIDER)
    {
        const float side = realDist(gen) < 0.5f ? -1.0f : 1.0f;
        midPos.x += side * (0.3f + realDist(gen) * 0.3f);
    }

	if (!game.startPitch()) // 투구를 시작할 수 없는 경우 함수를 종료한다.
        return;

    aiming = false;
    delivering = true;
    deliveryTime = 0.0f;
}

void Pitcher::render() const
{
    drawModel();
    if (!aiming || !trajectoryCount)
        return;

    auto& shader = ShaderManager::getInstance();
    glDisable(GL_DEPTH_TEST);
    shader.setMat4("default", "model", Matrix4{ 1.0f });
    shader.setFloat("default", "transparency", 0.5f);
    glPointSize(3.0f);
    glBindVertexArray(trajectoryVAO);
    glDrawArrays(GL_POINTS, 0, trajectoryCount);
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
}

void Pitcher::drawModel() const
{
    const auto sample = samplePose(deliveryTime);
    const Pose& p = sample.joints;
    const Vector3 origin = getPos() + moundOffset;
    auto& shader = ShaderManager::getInstance();
    auto& meshes = MeshManager::getInstance();
    shader.setFloat("default", "transparency", 1.0f);
    shader.setBool("default", "useTexture", false);

    const Vector3 jersey{ 0.65f, 0.12f, 0.12f };
    const Vector3 pants{ 0.88f, 0.88f, 0.84f };
    const Vector3 skin{ 0.84f, 0.62f, 0.43f };
    const Matrix4 mirror = glm::translate(Matrix4{ 1.0f }, origin)
        * glm::scale(Matrix4{ 1.0f }, Vector3{ -1,1,1 })
        * glm::translate(Matrix4{ 1.0f }, -origin);
    const auto drawPart = [&](const Matrix4& model, const Vector3& color, const char* mesh = "cube")
    {
        shader.setMat4("default", "model", mirror * model);
        shader.setVec3("default", "color", color);
        meshes.drawMesh(mesh);
    };
    const auto box = [&](const Vector3& position, const Vector3& size, const Vector3& color)
    {
        drawPart(glm::scale(glm::translate(Matrix4{ 1.0f }, origin + position), size), color);
    };
    const Vector3 up{ 0,1,0 };
    const Vector3 shoulderRight = sample.shoulders;
    const Vector3 hipRight = sample.pelvis;
    const Vector3 forward = glm::normalize(glm::cross(hipRight, up));
    const Matrix4 hipTurn{ Vector4(hipRight, 0), Vector4(glm::cross(forward, hipRight), 0),
        Vector4(forward, 0), Vector4(0,0,0,1) };
    const auto segment = [&](const Vector3& from, const Vector3& to,
        float width, float depth, const Vector3& color,
        Vector3 reference = { 1,0,0 }, float overlap = 0.0f)
    {
        const Vector3 y = glm::normalize(to - from);
        if (glm::abs(glm::dot(y, reference)) > 0.9f)
            reference = Vector3{ 0,1,0 };
        const Vector3 z = glm::normalize(glm::cross(reference, y));
        const Vector3 x = glm::cross(y, z);
        const Vector3 meshStart = from - y * overlap;
        const Matrix4 model{ Vector4(x * width, 0.0f), Vector4(to - meshStart, 0.0f),
            Vector4(z * depth, 0.0f), Vector4(origin + (meshStart + to) * 0.5f, 1.0f) };
        drawPart(model, color);
    };

    const Vector3 bodyUp = glm::normalize(p[Chest] - p[Hip]);
    const Vector3 waist = p[Hip] + bodyUp * .22f;
    segment(p[Hip], waist + bodyUp * .065f, .33f, .23f, jersey, hipRight);
    segment(waist, p[Chest] + bodyUp * .075f, .40f, .24f, jersey, shoulderRight);
    const auto jointCap = [&](const Vector3& pos, float radius, const Vector3& color) {
        drawPart(glm::scale(glm::translate(Matrix4{ 1.0f }, origin + pos),
            Vector3{ radius }), color, "sphere");
    };
    for (float side : { -1.0f, 1.0f })
        jointCap(p[Chest] + side * shoulderOffset * shoulderRight, .082f, jersey);
    for (Joint elbow : { RightElbow, LeftElbow })
        jointCap(p[elbow], .063f, jersey);
    for (Joint knee : { RightKnee, LeftKnee })
        jointCap(p[knee], .085f, pants);
    drawPart(glm::scale(glm::translate(Matrix4{ 1.0f }, origin + p[Hip]) * hipTurn,
        Vector3{ .34f,.16f,.23f }), pants);
    // 목은 몸통을 따라 앞으로 이동하고, 머리는 홈을 보도록 기울기를 일부만 따라간다.
    const float headPitch = 0.45f * glm::atan(bodyUp.z, bodyUp.y);
    const Matrix4 head = glm::rotate(glm::translate(Matrix4{ 1.0f },
        origin + p[Chest] + bodyUp * .12f),
        headPitch, Vector3{ 1,0,0 });
    const auto headPart = [&](const Vector3& offset, const Vector3& size, const Vector3& color)
    {
        drawPart(glm::scale(glm::translate(head, offset), size), color);
    };
    headPart({ 0,.10f,.03f }, { .20f,.22f,.20f }, skin);
    headPart({ 0,.22f,.04f }, { .22f,.06f,.24f }, jersey);
    headPart({ 0,.20f,.17f }, { .21f,.025f,.10f }, jersey);

    const Vector3 throwingShoulder = p[Chest] - shoulderOffset * shoulderRight;
    const Vector3 armPlane = glm::normalize(glm::cross(
        p[RightElbow] - throwingShoulder, p[RightHand] - p[RightElbow]));
    segment(throwingShoulder, p[RightElbow], .12f,.13f, jersey, armPlane, .05f);
    segment(p[RightElbow], p[RightHand], .10f,.10f, skin, armPlane);
    box(p[RightHand], { .09f,.09f,.09f }, skin);
    segment(p[Chest] + shoulderOffset * shoulderRight, p[LeftElbow], .12f,.13f, jersey,
        Vector3{ 1,0,0 }, .05f);
    segment(p[LeftElbow], p[LeftHand], .10f,.10f, skin);
    box(p[LeftHand], { .15f,.14f,.12f }, { .34f,.19f,.09f });

    const Vector3 base = p[Hip] - .04f * up;
    segment(base - .10f * hipRight, p[RightKnee], .16f,.17f, pants);
    segment(p[RightKnee], p[RightFoot], .13f,.14f, pants);
    segment(base + .10f * hipRight, p[LeftKnee], .16f,.17f, pants);
    segment(p[LeftKnee], p[LeftFoot], .13f,.14f, pants);
    box(p[RightFoot] + Vector3{ 0,0,.04f }, { .14f,.10f,.23f }, jersey);
    box(p[LeftFoot] + Vector3{ 0,0,.04f }, { .14f,.10f,.23f }, jersey);

    if (deliveryTime < releaseTime || releaseQueuedThisFrame)
    {
        const Vector3 ballHand = releaseQueuedThisFrame ? samplePose(releaseTime).joints[RightHand] : p[RightHand];
        drawPart(glm::scale(glm::translate(Matrix4{ 1.0f }, origin + ballHand + ballInHandOffset),
            Vector3{ .0365f }), Vector3{ 1.0f }, "sphere");
    }
}
