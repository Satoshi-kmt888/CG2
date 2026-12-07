#include "Random.h"

namespace Random {
	std::mt19937& GetEngine() {
		static std::mt19937 engine(std::random_device{}());
		return engine;
	}
}
