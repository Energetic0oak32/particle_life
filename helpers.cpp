#include "ball.hpp"
#include "helpers.hpp"

using namespace std;

pair<float, Vector2> GetDistanceDir(const Particle& p1, const Particle &p2)
{
    Vector2 diff;

    diff.x = p2.GetPos().x - p1.GetPos().x;
    diff.y = p2.GetPos().y - p1.GetPos().y;

    float distance = sqrt(diff.x * diff.x + diff.y * diff.y);

    if (distance == 0.0f)
    {
        return std::make_pair(0.0f, Vector2{1.0f, 0.0f});
    }

    Vector2 direction;

    direction.x = diff.x / distance;
    direction.y = diff.y / distance;


    return std::make_pair(distance, direction);
}

float GetDistanceFromMouse(const Particle& p1)
{
    Vector2 MousePos = GetMousePosition();

    Vector2 diff;

    diff.x = MousePos.x - p1.GetPos().x;
    diff.y = MousePos.y - p1.GetPos().y;

    float distance = sqrt(diff.x * diff.x + diff.y * diff.y);

    return distance;
}

void MoveParticles(vector<Particle*> &particles)
{
    Vector2 MousePos = GetMousePosition();
    Vector2 MouseDelta = GetMouseDelta();

    for(int i = 0; i < particles.size(); i++)
    {
        Vector2 temp = particles.at(i)->GetPos();
        temp.x += MouseDelta.x;
        temp.y += MouseDelta.y;
        particles.at(i)->SetPos(temp);
    }
}