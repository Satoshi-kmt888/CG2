#pragma once

#include <random>

namespace Random {
	std::mt19937& GetEngine();

	template<typename T> T Range(T min, T max) {
		if constexpr (std::is_integral_v<T>) {
			std::uniform_int_distribution<T> distribution(min, max);
			return distribution(GetEngine());
		} else {
			std::uniform_real_distribution<T> distribution(min, max);
			return distribution(GetEngine());
		}
	}
};
