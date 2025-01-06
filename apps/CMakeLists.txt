add_executable(cache cache.cpp)
target_link_libraries(
        cache PUBLIC
		sensorsphere
)


add_executable(forward forward.cpp)
target_link_libraries(
        forward PUBLIC
		sensorsphere
)

