add_executable(language)
target_compile_options(language PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_sources(language PRIVATE language.c)

add_executable(checked)
target_compile_options(checked PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_sources(checked PRIVATE checked.c)