#ifndef HELPER_HPP
#define HELPER_HPP

#include "ball.hpp"
#include <cmath>
#include <utility>
#include <vector>

std::pair<float, Vector2> GetDistanceDir(const Particle& p1, const Particle &p2);
//gets the distance and direction (direction beeing from p1 to p2)

float GetDistanceFromMouse(const Particle& p1);

void MoveParticles(std::vector<Particle*> &particles);

#endif
