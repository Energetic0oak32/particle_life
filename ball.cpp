//ball.cpp
#include "ball.hpp"
#include "helpers.hpp"
#include "config.hpp"

using namespace std;

Particle::Particle(int type, float radius, Vector2 pos)
{
    m_type = type;

    switch(type) 
    {
        case 1:
            m_color = PURPLE;
            break;

        case 2:
            m_color = BLUE;
            break;

        case 3:
            m_color = VIOLET;
            break;

        case 4:
            m_color = GOLD;
            break;

        case 5:
            m_color = BLACK;
            break;

        default:
            m_color = BLACK;
            break;
    }

    m_radius = radius;
    m_pos = pos;

    // A partícula começa parada
    m_velocity = {0.0f, 0.0f};
}

void Particle::ApplyGravity(const Particle& target, float dt, InteractionMatrix &p) //temporario
{   // force = G * (m1 * m2) / distanceSquared

    pair<float, Vector2> temp = GetDistanceDir(*this, target);

    int typeA = m_type;
    int typeB = target.GetType();

    float distance = temp.first;
    Vector2 direction = temp.second;

    float m1 = this->GetRadius();
    float m2 = target.GetRadius();

    if (distance < m1 + m2) return;
    
    float softening = 20.0f;

    float localGravity = GRAVITY * p.GetForce(typeA, typeB);

    float distanceSquared = distance * distance + softening * softening;

    float force = localGravity * (m1 * m2) / distanceSquared;

    float acceleration = force / m1;

    m_velocity.x += direction.x * acceleration * dt;
    m_velocity.y += direction.y * acceleration * dt;
}

void Particle::Update(float dt) //temporario
{   
    ResolveWallCollision();
    m_pos.x += m_velocity.x * dt;
    m_pos.y += m_velocity.y * dt;
}

void Particle::Draw() const
{
    DrawCircleV(m_pos, m_radius, m_color);
}

void Particle::ResolveWallCollision()
{
    // Parede esquerda
    if (m_pos.x - m_radius < 0)
    {
        m_pos.x = m_radius;
        m_velocity.x *= -WALLRESTITUTION;
    }

    // Parede direita
    if (m_pos.x + m_radius > WIDTH)
    {
        m_pos.x = WIDTH - m_radius;
        m_velocity.x *= -WALLRESTITUTION;
    }

    // Parede de cima
    if (m_pos.y - m_radius < 0)
    {
        m_pos.y = m_radius;
        m_velocity.y *= -WALLRESTITUTION;
    }

    // Parede de baixo
    if (m_pos.y + m_radius > HEIGHT)
    {
        m_pos.y = HEIGHT - m_radius;
        m_velocity.y *= -WALLRESTITUTION;
    }
}

void Particle::ResolveParticleCollision(Particle& other)
{
    std::pair<float, Vector2> info = GetDistanceDir(*this, other);

    float distance = info.first;
    Vector2 normal = info.second;

    float minDistance = m_radius + other.GetRadius();

    if(distance < minDistance)
    {
        // 1. Separar as partículas
        float overlap = minDistance - distance;

        Vector2 posA = this->GetPos();
        Vector2 posB = other.GetPos();

        posA.x -= normal.x * overlap * 0.5f;
        posA.y -= normal.y * overlap * 0.5f;

        posB.x += normal.x * overlap * 0.5f;
        posB.y += normal.y * overlap * 0.5f;

        this->SetPos(posA);
        other.SetPos(posB);

        // =========================
        // 2. Decompor velocidades
        // =========================

        Vector2 velocityA = this->GetVelocity();
        Vector2 velocityB = other.GetVelocity();

        float velocityAAlongNormal = 
            velocityA.x * normal.x + 
            velocityA.y * normal.y;

        float velocityBAlongNormal = 
            velocityB.x * normal.x + 
            velocityB.y * normal.y;

        Vector2 velocityANormal;
        velocityANormal.x = normal.x * velocityAAlongNormal;
        velocityANormal.y = normal.y * velocityAAlongNormal;

        Vector2 velocityBNormal;
        velocityBNormal.x = normal.x * velocityBAlongNormal;
        velocityBNormal.y = normal.y * velocityBAlongNormal;

        Vector2 velocityATangent;
        velocityATangent.x = velocityA.x - velocityANormal.x;
        velocityATangent.y = velocityA.y - velocityANormal.y;

        Vector2 velocityBTangent;
        velocityBTangent.x = velocityB.x - velocityBNormal.x;
        velocityBTangent.y = velocityB.y - velocityBNormal.y;

        // =========================
        // 3. Colisão elástica simples
        // =========================

        float e = RESTITUTION; // coeficiente de restituição

        float relativeVelocityAlongNormal = velocityBAlongNormal - velocityAAlongNormal;

        if(relativeVelocityAlongNormal > 0)
        {
            return;
        }

        float newVelocityAAlongNormal =
            ((1.0f - e) * velocityAAlongNormal + (1.0f + e) * velocityBAlongNormal) * 0.5f;

        float newVelocityBAlongNormal =
            ((1.0f + e) * velocityAAlongNormal + (1.0f - e) * velocityBAlongNormal) * 0.5f;

        Vector2 newVelocityANormal;
        newVelocityANormal.x = normal.x * newVelocityAAlongNormal;
        newVelocityANormal.y = normal.y * newVelocityAAlongNormal;

        Vector2 newVelocityBNormal;
        newVelocityBNormal.x = normal.x * newVelocityBAlongNormal;
        newVelocityBNormal.y = normal.y * newVelocityBAlongNormal;

        Vector2 newVelocityA;
        newVelocityA.x = velocityATangent.x + newVelocityANormal.x;
        newVelocityA.y = velocityATangent.y + newVelocityANormal.y;

        Vector2 newVelocityB;
        newVelocityB.x = velocityBTangent.x + newVelocityBNormal.x;
        newVelocityB.y = velocityBTangent.y + newVelocityBNormal.y;

        this->SetVelocity(newVelocityA);
        other.SetVelocity(newVelocityB);

        this->SetVelocity(newVelocityA);
        other.SetVelocity(newVelocityB);
    }
}

int Particle::GetType() const
{
    return m_type;
}

Vector2 Particle::GetPos() const
{
    return m_pos;
}

Vector2 Particle::GetVelocity() const
{
    return m_velocity;
}

float Particle::GetRadius() const
{
    return m_radius;
}

void Particle::SetVelocity(Vector2 velocity)
{
    m_velocity = velocity;
}

void Particle::SetPos(Vector2 pos)
{
    m_pos = pos;
}
