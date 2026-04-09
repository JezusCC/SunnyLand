cmake_minimum_required(VERSION 3.10.0)
project(SunnyLand VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 设置编译输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_CURRENT_SOURCE_DIR}/dist)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_CURRENT_SOURCE_DIR}/dist)

# 设置输入程序名,带平台
set(EXEC_TARGET ${PROJECT_NAME}-${CMAKE_SYSTEM_NAME})

add_executable(${EXEC_TARGET}
"src/main.cpp"
)

# ========== MSVC UTF-8 编码设置 ==========
if(MSVC)
    # 启用 UTF-8 编码编译
    target_compile_options(${EXEC_TARGET} PRIVATE /utf-8)
    # 启用多处理器编译
    target_compile_options(${EXEC_TARGET} PRIVATE /MP)
endif()

# 设置SDL3自带的CMake
set(SDL3_DIR ${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake)
find_package(SDL3 REQUIRED)
# 设置SDL3_image自带的CMake
set(SDL3_image_DIR ${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake)
find_package(SDL3_image REQUIRED)
# 设置SDL3_mixer自带的CMake
set(SDL3_mixer_DIR ${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake)
find_package(SDL3_mixer REQUIRED)
# 设置SDL3_ttf自带的CMake
set(SDL3_ttf_DIR ${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake)
find_package(SDL3_ttf REQUIRED)
# 设置glm
set(glm_DIR ${CMAKE_CURRENT_SOURCE_DIR}/glm/share/glm)
find_package(glm REQUIRED)
# 设置nlohmann_json
set(nlohmann_json_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nlohmann_json/share/cmake/nlohmann_json)
find_package(nlohmann_json REQUIRED)
# 设置spdlog
set(spdlog_DIR ${CMAKE_CURRENT_SOURCE_DIR}/spdlog/lib/cmake/spdlog)
find_package(spdlog REQUIRED)

# 链接库
set(SDL_DEP_LIBS SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer SDL3_ttf::SDL3_ttf glm::glm nlohmann_json::nlohmann_json spdlog::spdlog)
target_link_libraries(${EXEC_TARGET} ${SDL_DEP_LIBS})

# ========== 自动复制 DLL ==========
if(WIN32)
    # 获取 SDL3 的 DLL 路径
    get_target_property(SDL3_DLL SDL3::SDL3 IMPORTED_LOCATION)
    if(SDL3_DLL)
        add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_DLL}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
        )
        message(STATUS "Will copy SDL3 DLL from: ${SDL3_DLL}")
    else()
        # 如果获取不到，手动指定路径
        set(SDL3_DLL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/lib/x64/SDL3.dll")
        if(EXISTS "${SDL3_DLL_PATH}")
            add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${SDL3_DLL_PATH}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
            )
            message(STATUS "Will copy SDL3 DLL from: ${SDL3_DLL_PATH}")
        else()
            message(WARNING "SDL3.dll not found! Please copy manually.")
        endif()
    endif()
    # 获取 SDL3_image 的 DLL 路径
    get_target_property(SDL3_image_DLL SDL3_image::SDL3_image IMPORTED_LOCATION)
    if(SDL3_image_DLL)
        add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_image_DLL}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
        )
        message(STATUS "Will copy SDL3_image DLL from: ${SDL3_image_DLL}")
    else()
        # 如果获取不到，手动指定路径
        set(SDL3_image_DLL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/lib/x64/SDL3_image.dll")
        if(EXISTS "${SDL3_image_DLL_PATH}")
            add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${SDL3_image_DLL_PATH}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
            )
            message(STATUS "Will copy SDL3_image DLL from: ${SDL3_image_DLL_PATH}")
        else()
            message(WARNING "SDL3_image.dll not found! Please copy manually.")
        endif()
    endif()
    # 获取 SDL3_mixer 的 DLL 路径
    get_target_property(SDL3_mixer_DLL SDL3_mixer::SDL3_mixer IMPORTED_LOCATION)
    if(SDL3_mixer_DLL)
        add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_mixer_DLL}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
        )
        message(STATUS "Will copy SDL3_mixer DLL from: ${SDL3_mixer_DLL}")
    else()
        # 如果获取不到，手动指定路径
        set(SDL3_mixer_DLL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/lib/x64/SDL3_mixer.dll")
        if(EXISTS "${SDL3_mixer_DLL_PATH}")
            add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${SDL3_mixer_DLL_PATH}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
            )
            message(STATUS "Will copy SDL3_mixer DLL from: ${SDL3_mixer_DLL_PATH}")
        else()
            message(WARNING "SDL3_mixer.dll not found! Please copy manually.")
        endif()
    endif()
    # 获取 SDL3_ttf 的 DLL 路径
    get_target_property(SDL3_ttf_DLL SDL3_ttf::SDL3_ttf IMPORTED_LOCATION)
    if(SDL3_ttf_DLL)
        add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_ttf_DLL}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
        )
        message(STATUS "Will copy SDL3_ttf DLL from: ${SDL3_ttf_DLL}")
    else()
        # 如果获取不到，手动指定路径
        set(SDL3_ttf_DLL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/lib/x64/SDL3_ttf.dll")
        if(EXISTS "${SDL3_ttf_DLL_PATH}")
            add_custom_command(TARGET ${EXEC_TARGET} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${SDL3_ttf_DLL_PATH}" $<TARGET_FILE_DIR:${EXEC_TARGET}>
            )
            message(STATUS "Will copy SDL3_ttf DLL from: ${SDL3_ttf_DLL_PATH}")
        else()
            message(WARNING "SDL3_ttf.dll not found! Please copy manually.")
        endif()
    endif()
endif()