add_library(App STATIC)

target_sources(App
	PRIVATE
		Scene.cpp
		SortingManager.cpp
		App.cpp
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS include
		FILES
			include/app/Scene.hpp
			include/app/SortingManager.hpp
			include/app/App.hpp
)

target_link_libraries(App
	PRIVATE
		Threads::Threads
	PUBLIC
		SFML::Graphics
		Args
		Model
		Sorts
		Visual
)

