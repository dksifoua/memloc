add_executable(memloc_smoke)
target_link_libraries(memloc_smoke PRIVATE MemLoc::memloc)
target_link_libraries(memloc_smoke PRIVATE MemLoc::warnings)
target_sources(memloc_smoke PRIVATE smoke.c)
add_test(
    NAME memloc.smoke
    COMMAND memloc_smoke "${PROJECT_VERSION}"
)

add_executable(memloc_object_representation)
target_link_libraries(memloc_object_representation PRIVATE MemLoc::memloc)
target_link_libraries(memloc_object_representation PRIVATE MemLoc::warnings)
target_sources(memloc_object_representation PRIVATE object_representation.c)
add_test(
    NAME memloc.object_representation
    COMMAND memloc_object_representation
)

add_executable(memloc_checked_arithmetic)
target_link_libraries(memloc_checked_arithmetic PRIVATE MemLoc::memloc)
target_link_libraries(memloc_checked_arithmetic PRIVATE MemLoc::internal MemLoc::warnings)
target_sources(memloc_checked_arithmetic PRIVATE checked_arithmetic.c)
add_test(
    NAME memloc.checked_arithmetic
    COMMAND memloc_checked_arithmetic
)

add_executable(memloc_alignment)
target_link_libraries(memloc_alignment PRIVATE MemLoc::memloc)
target_link_libraries(memloc_alignment PRIVATE MemLoc::internal MemLoc::warnings)
target_sources(memloc_alignment PRIVATE alignment.c)
add_test(
    NAME memloc.alignment
    COMMAND memloc_alignment
)