add_executable(memloc_smoke)
target_link_libraries(memloc_smoke PRIVATE MemLoc::memloc)
target_sources(memloc_smoke PRIVATE smoke.c)

add_test(
    NAME memloc.smoke
    COMMAND memloc_smoke "${PROJECT_VERSION}"
)