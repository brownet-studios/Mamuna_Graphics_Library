cmake_minimum_required(VERSION 3.40)
project(Mamuna LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
	stb
	GIT_REPOSITORY https://github.com/nothings/stb.git
	GIT_TAG master
)

FetchContent_Declare(
	tgltf
	GIT_REPOSITORY https://github.com/syoyo/tinygltf.git
	GIT_TAG release
)

FetchContent_MakeAvailable(stb)
FetchContent_MakeAvailable(tgltf)


add_library(Mamuna STATIC external/glad/src/gl.c 
	src/Mamuna_Window.c src/Mamuna_Renderer.c src/Mamuna_Files.c
	src/Mamuna_Hashmap.c src/Mamuna_Vector.c src/Mamuna_Math.c
	src/Mamuna_Threads.c src/Mamuna_Scene.c
)


target_include_directories(Mamuna 
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
	${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include/
	"${stb_SOURCE_DIR}"
	"${tgltf_SOURCE_DIR}"
)

find_package(Threads REQUIRED)
if(UNIX)



	target_link_libraries(Mamuna PUBLIC Threads::Threads
		X11
		dl
		m
	)


endif()
if(WIN32)


	target_link_libraries(Mamuna PUBLIC Threads::Threads
		m
	)

endif()

