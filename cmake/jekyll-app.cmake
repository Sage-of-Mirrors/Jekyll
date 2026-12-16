file(GLOB_RECURSE JEKYLL_APP_SRC
    src/*.cpp
    src/*.h
	src/*.hpp
	include/*.h
	include/*.hpp
)

add_executable(jekyll-app WIN32 ${JEKYLL_APP_SRC})

set_target_properties(jekyll-app PROPERTIES OUTPUT_NAME "Jekyll")
target_link_libraries(jekyll-app PRIVATE chirp chirp::text SDL3::SDL3 imgui::imgui dawn::webgpu_dawn)
target_include_directories(jekyll-app PRIVATE include)
