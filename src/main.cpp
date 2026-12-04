#include <iostream>
#include <string_view>

#include <args/Args.hpp>
#include <args/Options.hpp>
#include <args/Usage.hpp>

#include <app/App.hpp>

void printError(const std::string_view sv) {
	std::cerr << "\033[31m" << sv << "\033[0m\n";
}

int main(const int argc, const char* argv[]) {
	auto expectedOptions = Args::parse(argc, argv);
	if (!expectedOptions) {
		printError(expectedOptions.error());
		return 1;
	}
	const Options& options = expectedOptions.value();

	if (options.help || options.list) {
		if (options.help) Usage::help();
		if (options.list) Usage::list();
		return 0;
	}

	App app{ options };
	app.run();
	return 0;
}
