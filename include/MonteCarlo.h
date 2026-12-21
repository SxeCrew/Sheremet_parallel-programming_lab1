#ifndef SYSTEM_THREADS_MONTE_CARLO_H
#define SYSTEM_THREADS_MONTE_CARLO_H

#include <cstddef>
#include <cstdint>

double estimateCircleArea(std::uint64_t radius, std::size_t threadCount, std::uint64_t trials, std::uint64_t seed);

#endif
