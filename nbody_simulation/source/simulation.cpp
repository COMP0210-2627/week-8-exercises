#include <iostream>
#include <array>
#include <vector>
#include <cmath>
#include "VecUtils.hpp"
#include "ArrayOfStructures.hpp"
#include "StructureOfArrays.hpp"
#include <string>
#include <fstream>

using namespace VecUtils;
using real = float;

#include "timer.hpp"

void Timer::reset() {
    curr = Clock::now();
}

double Timer::elapsed() const {
    return std::chrono::duration_cast<Second>(Clock::now() - curr).count();
}

void save_snapshots(std::vector<std::vector<std::array<real, 2UL>>> &snapshots, const std::string filename)
{
    std::fstream file;
    file.open(filename, std::fstream::out);
    if (!file)
    {
        throw std::runtime_error("File open error.");
    }

    for (std::size_t t = 0; t < snapshots.size(); t++)
    {
        file << t << " ";
        for (auto &x : snapshots[t])
        {
            file << x[0] << " " << x[1] << " ";
        }
        file << "\n";
    }

    file.close();
}


void save_snapshots(std::vector<array<std::vector<real>,2>> &snapshots, const std::string filename)
{
    std::fstream file;
    file.open(filename, std::fstream::out);
    if (!file)
    {
        throw std::runtime_error("File open error.");
    }

    for (std::size_t t = 0; t < snapshots.size(); t++)
    {
        file << t << " ";
        for(std::size_t i; i < snapshots[t][0].size(); i++)
        {
            file << snapshots[t][0][i] << " " << snapshots[t][1][i] << " ";
        }
        file << "\n";
    }

    file.close();
}

int main()
{
    // Set up randomised initial conditions
    size_t steps = 10000;
    Timer timer;
    
    // AoS implementation
    std::vector<Particle<real, 2>> particles = RandomDistribution<real,2>(512, 385, {0,0}, {100,100});
    timer.reset();
    std::vector<std::vector<array<real,2>>> snapshots = sim_AoS(particles, steps, 0.01f, 50);
    double t = timer.elapsed();
    std::cout << "Simulation time (AoS) = " << t << std::endl;
    save_snapshots(snapshots, "outputAOS.txt");

    // SoA implementation
    // ParticleSet<real, 2> particleSet = RandomSet<real,2>(512, 385, {0,0}, {100,100});
    // timer.reset();
    // auto snapshots2 = sim_SoA(particleSet, steps, 0.01f, 10);
    // double t2 = timer.elapsed();
    // std::cout << "Simulation time (SoA) = " << t2 << std::endl;
    // save_snapshots(snapshots2, "outputSOA.txt");

    return 0;
}

