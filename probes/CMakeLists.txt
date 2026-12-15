add_executable(language)
target_sources(language PRIVATE language.c)
target_link_libraries(language PRIVATE MemLoc::warnings)

add_executable(checked)
target_sources(checked PRIVATE checked.c)
target_link_libraries(checked PRIVATE MemLoc::warnings)

add_executable(layout)
target_sources(layout PRIVATE layout.c)
target_link_libraries(layout PRIVATE MemLoc::warnings)