#pragma once

#include "VecUtils.hpp"

using std::array;
using std::size_t;
using namespace VecUtils;
#include <iostream>

/**
 * @brief Calculates the gravitational force between two particles, using G=1. Applies force softening using eps.
 * 
 * @tparam REAL 
 * @tparam N 
 * @param pos1 
 * @param pos2 
 * @param m1 
 * @param m2 
 * @param eps 
 * @return array<REAL, N> 
 */
template<typename REAL, size_t N>
array<REAL, N> inv_sqr_distance_softened(const array<REAL,N> &pos1, const array<REAL,N> &pos2, REAL eps=0.1)
{
    array<REAL,N> r = pos2 - pos1;
    REAL r2 = sqrmag(r) + eps*eps;
    REAL inv_r = 1/std::sqrt(r2);
    return inv_r*inv_r*inv_r*r;
}