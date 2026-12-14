#pragma once
#include "VecUtils.hpp"
#include <vector>
#include <random>
#include "Physics.hpp"
#include <iostream>

using namespace VecUtils;
using std::array;
using std::size_t;

// An AoS implementation of particles
template <typename REAL, size_t Ndim>
class Particle
{
public:
    using vec = array<REAL, Ndim>;

    Particle(vec p, REAL m) : pos(p), mass(m)
    {
        acc = zero<REAL,Ndim>();
        vel = zero<REAL,Ndim>();
    }

    void resetAcceleration()
    {
        acc = zero<REAL,Ndim>();
    }

    const vec &getAcc() { return acc; }
    const vec &getVel() { return vel; }
    const vec &getPos() { return pos; }
    REAL getMass() { return mass; }

    void apply_acceleration(const vec &a)
    {
        acc += a;
    }

    void update_velocity(const REAL dt)
    {
        vel += acc * dt;
    }

    void update_position(const REAL dt)
    {
        pos += vel * dt;
    }

    vec pos;
    vec vel;
    vec acc;
    REAL mass;
};

// Simulate using an array of structures
template <typename REAL, size_t Ndim>
std::vector<std::vector<array<REAL,Ndim>>> sim_AoS(std::vector<Particle<REAL, Ndim>> &particles, size_t steps, REAL dt, size_t record_interval=1)
{
    const size_t n_particles = particles.size();
    size_t snaps = steps / record_interval;
    if (steps % record_interval != 0) snaps++;
    size_t s = 0;
    std::vector<std::vector<array<REAL,Ndim>>> snapshots(snaps);
    for (size_t t = 0; t < steps; t++)
    {
        // reset accelerations
        for (auto &p : particles)
        {
            p.resetAcceleration();
        }

        // calculate acceleration
        for (size_t i = 0; i < n_particles; i++)
        {
            for (size_t j = i+1; j < n_particles; j++)
            {
                array<REAL,Ndim> force = inv_sqr_distance_softened(particles[i].getPos(), particles[j].getPos());
                particles[i].apply_acceleration(force*particles[j].mass);
                particles[j].apply_acceleration(force*-particles[i].mass);
            }
        }

        // update position and velocity
        for (size_t i = 0; i < n_particles; i++)
        {
            particles[i].update_velocity(dt);
            particles[i].update_position(dt);
        }

        if (t % record_interval == 0)
        {
            for (auto &p : particles)
            {
                snapshots[s].push_back(p.getPos());
            }
            s++;
        }
    }

    return snapshots;
}

template <typename REAL, size_t Ndim>
std::vector<Particle<REAL, Ndim>> RandomDistribution(size_t N_p, int seed, array<REAL, Ndim> lowerBounds, array<REAL, Ndim> upperBounds)
{
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<REAL> udist(0, 1);

    std::vector<Particle<REAL, Ndim>> particles;

    for (size_t i = 0; i < N_p; i++)
    {
        array<REAL, Ndim> x = randVec(rng, udist, lowerBounds, upperBounds);
        REAL m = udist(rng) * 1e1;
        particles.push_back(Particle(x, m));
    }

    return particles;
}