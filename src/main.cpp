#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "MonteCarlo.h"

static std::uint64_t parseNumber(std::string text, const std::string & name, std::uint64_t minimum)
{
  if (text.starts_with('+')) {
    text.erase(text.begin());
  }
  if (text.empty() || (text.find_first_not_of("0123456789") != std::string::npos)) {
    throw std::invalid_argument("invalid " + name);
  }

  const auto value = std::stoull(text);
  if (value < minimum) {
    throw std::invalid_argument(name + " must be at least " + std::to_string(minimum));
  }
  return value;
}

int main(int argc, char * argv[])
{
  constexpr int minArgumentCount = 2;
  constexpr int maxArgumentCount = 3;
  if ((argc < minArgumentCount) || (argc > maxArgumentCount)) {
    std::cerr << "Usage: system-threads tries [seed]\n";
    return EXIT_FAILURE;
  }

  try {
    constexpr int trialsIndex = 1;
    constexpr int seedIndex = 2;
    constexpr std::uint64_t minPositive = 1;
    const auto trials = parseNumber(argv[trialsIndex], "tries", minPositive);
    std::uint64_t seed = 0;
    if (argc == maxArgumentCount) {
      seed = parseNumber(argv[seedIndex], "seed", 0);
    }

    constexpr int decimalPlaces = 3;
    std::cout << std::fixed << std::setprecision(decimalPlaces);

    std::string radiusText{};
    while (std::cin >> radiusText) {
      const auto radius = parseNumber(radiusText, "radius", minPositive);
      std::string threadsText{};
      if (!(std::cin >> threadsText)) {
        throw std::invalid_argument("missing thread count after radius");
      }

      const auto threads = parseNumber(threadsText, "threads", minPositive);
      if (threads > std::numeric_limits<std::size_t>::max()) {
        throw std::out_of_range("thread count");
      }

      const auto start = std::chrono::steady_clock::now();
      const double area = estimateCircleArea(radius, static_cast<std::size_t>(threads), trials, seed);
      const auto finish = std::chrono::steady_clock::now();

      const std::chrono::duration<double, std::milli> elapsed = finish - start;
      std::cout << elapsed.count() << ' ' << area << std::endl;
    }
    if (std::cin.bad() || !std::cin.eof()) {
      throw std::runtime_error("failed to read input");
    }
  } catch (const std::out_of_range &) {
    std::cerr << "Error: number is too large\n";
    return EXIT_FAILURE;
  } catch (const std::exception & error) {
    std::cerr << "Error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
