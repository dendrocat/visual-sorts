add_library(Args STATIC)

target_sources(Args
	PRIVATE
		OptionSpec.hpp
		VisualNames.hpp
		ArgsErrors.hpp
		ArgsParser.hpp
		ArgsParser.cpp
		ArgsValidator.hpp
		ArgsValidator.cpp
		Args.cpp
		Usage.cpp

	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS include
		FILES
			include/args/Options.hpp
			include/args/Args.hpp
			include/args/Usage.hpp
)

target_link_libraries(Args PUBLIC Includes)
