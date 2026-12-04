#include "ArgsValidator.hpp"

#include <string>

#include "ArgsErrors.hpp"

#include "OptionSpec.hpp"

template <std::integral TNum>
void ArgsValidator::validateRange(TNum check, TNum minValue, TNum maxValue,
								  std::string_view name) {
	if (check < minValue || check > maxValue)
		throw ValidationError(std::string(name) + " must be in [" +
							  std::to_string(minValue) + ", " + std::to_string(maxValue) +
							  "]. Got: " + std::to_string(check));
}

void ArgsValidator::validateComplexity(sorts::Complexity complexity) {
	if (complexity == sorts::Complexity::None)
		throw ValidationError("No sorts for execution");
}

void ArgsValidator::validate(const Options& options) {
	validateRange(options.vectorSize, args::minVectorSize, args::maxVectorSize,
				  "Array size");
	validateRange(options.gateSteps, args::minGateSteps, args::maxGateSteps,
				  "Operations per frame");

	validateComplexity(options.complexity);
}
