#include "MonteCarlo.h"

#include <random>
#include <thread>
#include <vector>

static std::uint64_t countHits(std::uint64_t trials, std::uint64_t seed)
{
  constexpr double unitRadius = 1.0;
  std::mt19937_64 generator(seed);
  std::uniform_real_distribution<double> coordinate(-unitRadius, unitRadius);
  std::uint64_t hits = 0;

  for (std::uint64_t i = 0; i < trials; ++i) {
    const double x = coordinate(generator);
    const double y = coordinate(generator);
    if ((x * x + y * y) <= unitRadius * unitRadius) {
      ++hits;
    }
  }
  return hits;
}

double estimateCircleArea(std::uint64_t radius, std::size_t threadCount, std::uint64_t trials, std::uint64_t seed)
{
  const auto trialsPerThread = trials / threadCount;
  const auto remainder = trials % threadCount;

  std::vector<std::uint64_t> hits(threadCount);
  std::vector<std::jthread> workers{};
  workers.reserve(threadCount);

  for (std::size_t i = 0; i < threadCount; ++i) {
    auto share = trialsPerThread;
    if (i < remainder) {
      ++share;
    }

    workers.emplace_back([&hits, i, share, seed] {
      const auto threadSeed = seed + i;
      hits[i] = countHits(share, threadSeed);
    });
  }

  for (auto & worker: workers) {
    worker.join();
  }

  std::uint64_t totalHits = 0;
  for (const auto threadHits: hits) {
    totalHits += threadHits;
  }

  const double fraction = static_cast<double>(totalHits) / static_cast<double>(trials);
  constexpr double radiiPerDiameter = 2.0;
  const double diameter = radiiPerDiameter * static_cast<double>(radius);
  const double squareArea = diameter * diameter;
  return squareArea * fraction;
}
