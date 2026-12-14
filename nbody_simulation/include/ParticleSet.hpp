#pragma once 

#include "VecUtils.hpp"
#include <vector>
#include <array>
#include "omp.h"

using std::array;

// A SoA implementation of particles
template<typename REAL, size_t Ndim>
class ParticleSet
{
public:
    using vec = array<REAL, Ndim>;

    ParticleSet(size_t N_p)
    {
        acc = std::vector<vec>(N_p);
        vel = std::vector<vec>(N_p);
        pos = std::vector<vec>(N_p);
        mass = std::vector<REAL>(N_p);
        n_particles = N_p;

        //buffers for omp reduction
        int num_threads = omp_get_max_threads();
        std::cout << "Num threads = " << num_threads << std::endl;
        acc_buffers = std::vector<std::vector<vec>>(num_threads);
        for(int i = 0; i < num_threads; i++)
        {
            acc_buffers[i] = std::vector<vec>(N_p);
        }
    }

    template<typename RNG, typename DIST>
    void random_init(RNG rng, DIST dist, vec lowerBound, vec upperBound, REAL mass_scale)
    {
        for(size_t i = 0; i < n_particles; i++)
        {
            vel[i] = zero<REAL,Ndim>();
            acc[i] = zero<REAL,Ndim>();
            pos[i] = randVec(rng, dist, lowerBound, upperBound);
            mass[i] = dist(rng) * mass_scale;
        }
    }

    void calculate_accelerations()
    {
        // reset accelerations
        for(size_t i = 0; i < n_particles; i++)
        {
            acc[i] = zero<REAL,Ndim>();
        }

        // accumulate forces using manual reduction
        #pragma omp parallel
        {
            int thread = omp_get_thread_num();

            #pragma omp for schedule(dynamic)
            for (size_t i = 0; i < n_particles; i++)
            {
                for (size_t j = i + 1; j < n_particles; j++)
                {
                    vec force = inv_sqr_distance_softened(pos[i], pos[j]);
                    acc_buffers[thread][i] += force * mass[j];
                    acc_buffers[thread][j] -= force * mass[i];
                }
            }

            #pragma omp critical
            {
                for(size_t i = 0; i < n_particles; i++)
                {
                    acc[i] += acc_buffers[thread][i];
                }
            }
        }
    }

    void updateVelocities(REAL dt)
    {
        for(size_t i = 0; i < n_particles; i++)
        {
            vel[i] += acc[i]*dt;
        }    
    }

    void updatePositions(REAL dt)
    {
        for(size_t i = 0; i < n_particles; i++)
        {
            pos[i] += vel[i] * dt;
        }
    }

    std::vector<vec> get_positions(){return pos;}

    size_t size(){return n_particles;}

private:
    size_t n_particles;
    std::vector<vec> acc;
    std::vector<std::vector<vec>> acc_buffers;
    std::vector<vec> vel;
    std::vector<vec> pos;
    std::vector<REAL> mass;
};

// simulate using a structure of arrays
template<typename REAL, size_t Ndim>
std::vector<std::vector<array<REAL,Ndim>>> sim_SoA(ParticleSet<REAL, Ndim> &particleSet, size_t steps, REAL dt, size_t record_interval = 1)
{
    const size_t n_particles = particleSet.size();
    size_t snaps = steps / record_interval;
    if (steps % record_interval != 0) snaps++;
    size_t s = 0;
    std::vector<std::vector<array<REAL,Ndim>>> snapshots(snaps);
    for(size_t t = 0; t < steps; t++)
    {
        particleSet.calculate_accelerations();
        particleSet.updateVelocities(dt);
        particleSet.updatePositions(dt);

        if (t % record_interval == 0)
        {
            snapshots[s] = particleSet.get_positions();
            s++;
        }
    }

    return snapshots;
}

template <typename REAL, size_t Ndim>
ParticleSet<REAL,Ndim> RandomSet(size_t N_p, int seed, array<REAL, Ndim> lowerBounds, array<REAL, Ndim> upperBounds)
{
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<REAL> udist(0, 1);

    ParticleSet<REAL,Ndim> particles(N_p);
    particles.random_init(rng, udist, lowerBounds, upperBounds, 10);

    return particles;
}