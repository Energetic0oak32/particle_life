//ball.hpp

#ifndef PARTICLE_HPP
#define PARTICLE_HPP

#include <iostream>
#include <raylib.h>

class Particle
{
    private:
        Vector2 m_pos;
        Vector2 m_velocity;
        float m_radius;
        Color m_color;
        int m_type;

    public:
        Particle(int type, float radius, Vector2 pos); //velocity é sempre zero no começo

        void Update(float dt);
        void Draw() const;

        void ResolveWallCollision();
        void ResolveParticleCollision(Particle& other);

        int GetType() const;
        Vector2 GetPos() const;
        Vector2 GetVelocity() const;
        float GetRadius() const;

        void SetVelocity(Vector2 velocity);
        void SetPos(Vector2 pos);
        void ApplyGravity(const Particle& target, float dt);
};

#endif