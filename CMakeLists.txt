cmake_minimum_required(VERSION 3.16)

project(BendyPSP C)

add_executable(${PROJECT_NAME}
    src/input.c
    src/map.c
    src/main.c
)

target_compile_features(${PROJECT_NAME} PRIVATE c_std_99)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Werror)

if(PSP)
    create_pbp_file(
        TARGET ${PROJECT_NAME}
        ICON_PATH NULL
        BACKGROUND_PATH NULL
        PREVIEW_PATH NULL
        TITLE "BendyPSP Prototype"
        VERSION 01.00
    )
endif()
