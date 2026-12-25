cmake_minimum_required(VERSION 3.20)

# Créer un fichier d'en-tête avec les informations de version
configure_file(
    src/version.h.in
    generated/version.h
)


set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find i18n files automatically (sorted for deterministic builds)
file(GLOB ${PROJECT_NAME}_TS_FILES
    LIST_DIRECTORIES false
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/i18n/*.ts")
list(SORT ${PROJECT_NAME}_TS_FILES)
set(${PROJECT_NAME}_I18N_NAMES ${${PROJECT_NAME}_TS_FILES})
list(TRANSFORM ${PROJECT_NAME}_I18N_NAMES REPLACE "^i18n/bentopack_" "QStringLiteral(\"")
list(TRANSFORM ${PROJECT_NAME}_I18N_NAMES REPLACE "\\.ts$" "\"),")
list(APPEND ${PROJECT_NAME}_I18N_NAMES "QStringLiteral(\"system\")")
list(JOIN ${PROJECT_NAME}_I18N_NAMES "\n    " I18N_NAMES_JOINED)
set(${PROJECT_NAME}_I18N_SHORT ${${PROJECT_NAME}_I18N_NAMES})
list(TRANSFORM ${PROJECT_NAME}_I18N_SHORT REPLACE "_[A-Z]+" "")
list(REMOVE_DUPLICATES ${PROJECT_NAME}_I18N_SHORT)
list(JOIN ${PROJECT_NAME}_I18N_SHORT "\n    " I18N_NAMES_JOINED_SHORT)

configure_file(
    src/i18n.h.in
    generated/i18n.h
    NEWLINE_STYLE UNIX
    @ONLY
)

set(BentoPackCore_SRC
    src/controller/projectcontroller.cpp
    src/model/spritedocument.cpp
    src/packer/atlaspacker.cpp
    src/packer/maxrectspacker.cpp
    src/packer/tightpolygonpacker.cpp
    src/packer/vramtexturecompressor.cpp
    src/packer/multiatlaspacker.cpp
    src/packer/multipagepacker.cpp
    src/animation/animationplayer.cpp
    src/commands/commands.cpp
    src/extractor.cpp
    src/extractor/extractorregistry.cpp
    src/extractor/retroprofileregistry.cpp
    src/config/appconfig.cpp
    src/image/spritedetector.cpp
    src/image/colorpalettepresets.cpp
    src/image/pixelhash.cpp
    src/image/retrolinterhelper.cpp
    src/packer/celdeduplicator.cpp
    src/packer/deltapatchslicer.cpp
    src/project/sessionmanager.cpp
    src/project/projectmanager.cpp
    src/filters/filterregistry.cpp
    src/commands/filtercommands.cpp
    src/localizationmanager.cpp
    src/zip/miniz.c
    src/version.h.in
    src/haiku.PackageInfo.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/version.h
    ${CMAKE_CURRENT_BINARY_DIR}/generated/i18n.h
    src/cli/cliparser.cpp
    src/cli/clipackpipeline.cpp
    src/cli/native_commands.cpp
    src/cli/watch_daemon.cpp
    src/watcher/livewatchmanager.cpp
    src/geometry/contourtracer.cpp
    src/geometry/polygonsimplifier.cpp
    src/geometry/triangulator.cpp
    src/geometry/polygonmerger.cpp
    src/commands/meshcommands.cpp
    src/simd/cpu_features.cpp
    src/simd/simd_kernels_scalar.cpp
    ${CMAKE_SOURCE_DIR}/palettes/palettes.qrc
)

# SIMD Architecture & Hardware Acceleration Support (Chantier M14 - Palier 2)
include(CheckCXXCompilerFlag)
include(CheckCXXSourceCompiles)

# Determine target architecture (accounting for macOS cross-compilation via CMAKE_OSX_ARCHITECTURES)
set(TARGET_IS_X86 FALSE)
set(TARGET_IS_ARM FALSE)

if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    if(CMAKE_OSX_ARCHITECTURES MATCHES "x86_64|i386")
        set(TARGET_IS_X86 TRUE)
    endif()
    if(CMAKE_OSX_ARCHITECTURES MATCHES "arm64|aarch64")
        set(TARGET_IS_ARM TRUE)
    endif()
else()
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|i[3-6]86")
        set(TARGET_IS_X86 TRUE)
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64")
        set(TARGET_IS_ARM TRUE)
    endif()
endif()

if(TARGET_IS_X86)
    check_cxx_compiler_flag("-mavx2" COMPILER_SUPPORTS_AVX2)
    if(COMPILER_SUPPORTS_AVX2)
        # Keep AVX2 scoped to __attribute__((target("avx2"))) functions inside simd_kernels_avx2.cpp
        # so shared inline/template code in that TU cannot emit AVX2 on non-AVX2 CPUs.
        set(AVX2_COMPILE_FLAGS "-O3")
    elseif(MSVC)
        check_cxx_compiler_flag("/arch:AVX2" COMPILER_SUPPORTS_MSVC_AVX2)
        if(COMPILER_SUPPORTS_MSVC_AVX2)
            set(COMPILER_SUPPORTS_AVX2 TRUE)
            set(AVX2_COMPILE_FLAGS "/arch:AVX2")
        endif()
    endif()
endif()

if(COMPILER_SUPPORTS_AVX2)
    message(STATUS "AVX2 SIMD acceleration enabled for BentoPack filters")
    list(APPEND BentoPackCore_SRC src/simd/simd_kernels_avx2.cpp)
    set_source_files_properties(src/simd/simd_kernels_avx2.cpp PROPERTIES COMPILE_FLAGS "${AVX2_COMPILE_FLAGS}")
    add_compile_definitions(BENTOPACK_HAS_AVX2)
endif()

if(TARGET_IS_ARM)
    check_cxx_source_compiles("
        #include <arm_neon.h>
        int main() {
            uint8x8_t v = vdup_n_u8(0);
            (void)v;
            return 0;
        }
    " COMPILER_SUPPORTS_NEON)
    if(COMPILER_SUPPORTS_NEON)
        message(STATUS "ARM NEON SIMD acceleration enabled for BentoPack filters")
        list(APPEND BentoPackCore_SRC src/simd/simd_kernels_neon.cpp)
        add_compile_definitions(BENTOPACK_HAS_NEON)
    endif()
endif()

# Copy palettes directory to build bin directory for runtime discovery
file(COPY "${CMAKE_SOURCE_DIR}/palettes" DESTINATION "${CMAKE_BINARY_DIR}/bin")


set(BentoPackCore_INCLUDE
    include/bentopackcore_export.h
    include/config/appconfig.h
    include/controller/projectcontroller.h
    include/model/spritedocument.h
    include/packer/atlaspacker.h
    include/packer/maxrectspacker.h
    include/packer/tightpolygonpacker.h
    include/packer/vramtexturecompressor.h
    include/packer/multiatlaspacker.h
    include/packer/multipagepacker.h
    include/packer/celdeduplicator.h
    include/packer/deltapatchslicer.h
    include/animation/animationplayer.h
    include/commands/commands.h
    include/commands/filtercommands.h
    include/image/spritedetector.h
    include/image/colorpalettepresets.h
    include/image/pixelhash.h
    include/image/retrolinterhelper.h
    include/project/sessionmanager.h
    include/project/projectmanager.h
    include/filters/filterplugin.h
    include/filters/filterregistry.h
    include/localizationmanager.h
    include/extractor/extractor.h
    include/extractor/extractorregistry.h
    include/extractor/retrotiledecoder.h
    include/extractor/romprobe.h
    include/extractor/retroprofileregistry.h
    include/extractor/export.h
    include/zip/miniz.h
    include/cli/cliparser.h
    include/cli/clipackpipeline.h
    include/cli/native_commands.h
    include/cli/watch_daemon.h
    include/watcher/livewatchmanager.h
    include/geometry/contourtracer.h
    include/geometry/polygonsimplifier.h
    include/geometry/triangulator.h
    include/geometry/polygonmerger.h
    include/commands/meshcommands.h
)

set(BentoPackWidgets_SRC
    src/mainwindow.cpp
    src/mainwindow_events.cpp
    src/mainwindow_callbacks.cpp
    src/mainwindow_animation.cpp
    src/mainwindow_frames.cpp
    src/mainwindow_atlas.cpp
    src/controller/animationcontroller.cpp
    src/controller/atlasviewcontroller.cpp
    src/arrangementmodel.cpp
    src/aboutdialog.cpp
    src/atlasboxitem.cpp
    src/widgets/githistorydock.cpp
    src/widgets/settingsdialog.cpp
    src/widgets/filmstriplistwidget.cpp
    src/widgets/timelinefilmstripwidget.cpp
    src/widgets/exportdialog.cpp
    src/widgets/filterdialogbase.cpp
    src/widgets/filtermenubuilder.cpp
    src/widgets/polygonmeshdialog.cpp
    src/widgets/pixelcanvas.cpp
    src/widgets/pixeleditordialog.cpp
    src/widgets/layerstackwidget.cpp
    src/widgets/colorpickerwidget.cpp
    src/widgets/branchselectiondialog.cpp
    src/widgets/openmediaconflictdialog.cpp
    src/widgets/watchconfigdialog.cpp
)

set(BentoPackWidgets_UI
    src/mainwindow.ui
    src/widgets/exportdialog.ui
)

set(BentoPackWidgets_INCLUDE
    include/bentopackwidgets_export.h
    include/mainwindow.h
    include/controller/animationcontroller.h
    include/controller/atlasviewcontroller.h
    include/arrangementmodel.h
    include/aboutdialog.h
    include/atlasboxitem.h
    include/widgets/githistorydock.h
    include/widgets/settingsdialog.h
    include/widgets/filmstriplistwidget.h
    include/widgets/timelinefilmstripwidget.h
    include/widgets/exportdialog.h
    include/widgets/filterdialogbase.h
    include/widgets/filtermenubuilder.h
    include/widgets/branchselectiondialog.h
    include/widgets/openmediaconflictdialog.h
    include/widgets/polygonmeshdialog.h
    include/widgets/pixelcanvas.h
    include/widgets/pixeleditordialog.h
    include/widgets/layerstackwidget.h
    include/widgets/colorpickerwidget.h
    include/widgets/watchconfigdialog.h
)

# 1. BentoPackCore: Pure headless library (Qt6::Core, Qt6::Gui, Qt6::Concurrent, Qt6::Network - ZERO Qt6::Widgets)
add_library(BentoPackCore SHARED
    ${BentoPackCore_SRC}
    ${BentoPackCore_INCLUDE}
)

set_target_properties(BentoPackCore PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_compile_definitions(BentoPackCore PRIVATE
    BENTOPACK_CORE_LIBRARY
    BENTOPACK_INSTALL_LIBDIR="${CMAKE_INSTALL_LIBDIR}"
)

file(GLOB_RECURSE PLUGIN_I18N_SOURCES
    "${CMAKE_SOURCE_DIR}/plugins/*.cpp"
    "${CMAKE_SOURCE_DIR}/plugins/*.h"
    "${CMAKE_SOURCE_DIR}/plugins/*.ui"
)

qt_add_translations(BentoPackCore
    TS_FILES
        ${${PROJECT_NAME}_TS_FILES}
    SOURCES
        ${BentoPackCore_SRC}
        ${BentoPackCore_INCLUDE}
        ${BentoPackWidgets_SRC}
        ${BentoPackWidgets_UI}
        ${BentoPackWidgets_INCLUDE}
        ${PLUGIN_I18N_SOURCES}
    RESOURCE_PREFIX
        "/i18n"
    LUPDATE_OPTIONS
        -no-obsolete        # delete vanished entries
        -locations none     # DELETE ALL <location> TAGS
)

set_source_files_properties(${CMAKE_SOURCE_DIR}/LICENSE PROPERTIES
    QT_RESOURCE_ALIAS "LICENSE"
)
set_source_files_properties(res/pricing.json PROPERTIES
    QT_RESOURCE_ALIAS "pricing.json"
)

qt6_add_resources(BentoPackCore "text"
    PREFIX "text"
    FILES
    ${CMAKE_SOURCE_DIR}/LICENSE
    about.txt
    res/pricing.json
)

target_include_directories(BentoPackCore PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/zip>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/bentopack>
)

target_link_libraries(BentoPackCore PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Concurrent
    Qt6::Network
)

if(LibGit2_FOUND)
    target_link_libraries(BentoPackCore PRIVATE LibGit2::LibGit2)
endif()

if(WebP_FOUND)
    target_link_libraries(BentoPackCore PRIVATE WebP::webp)
endif()

if(TARGET basisu_encoder)
    target_include_directories(BentoPackCore PRIVATE
        $<BUILD_INTERFACE:${basis_universal_SOURCE_DIR}>
        $<BUILD_INTERFACE:${basis_universal_SOURCE_DIR}/encoder>
        $<BUILD_INTERFACE:${basis_universal_SOURCE_DIR}/transcoder>
    )
    target_link_libraries(BentoPackCore PRIVATE basisu_encoder)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(BentoPackCore PRIVATE -fno-strict-aliasing)
    endif()
endif()

# 2. BentoPackWidgets: GUI library depending on BentoPackCore and Qt6::Widgets
add_library(BentoPackWidgets SHARED
    ${BentoPackWidgets_SRC}
    ${BentoPackWidgets_UI}
    ${BentoPackWidgets_INCLUDE}
)

set_target_properties(BentoPackWidgets PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_compile_definitions(BentoPackWidgets PRIVATE
    BENTOPACK_WIDGETS_LIBRARY
)

qt6_add_resources(BentoPackWidgets "images"
    PREFIX "drawer"
    FILES
    play.png
    pause.png
    stop.png
    plus.png
    minus.png
    icons/tool_select.png
    icons/tool_slice.png
    icons/tool_trim.png
    icons/tool_remove_bg.png
    icons/bentopack.png
    icons/bentopack.webp
    icons/gallus_tech.webp
    icons/gallus_tech.png
    icons/pencil.png
    icons/eraser.png
    icons/paint_bucket.png
    icons/pipette.png
    icons/polygons.png
    icons/select_rectangular.png
    icons/magic_wand.png
    icons/flip_horizontal.png
    icons/flip_vertical.png
    icons/rotate_right.png
    icons/rotate_left.png
    icons/delete_selection.png
    icons/undo.png
    icons/redo.png
    icons/target.png
    icons/paintbrush.png
    icons/link.png
)

target_include_directories(BentoPackWidgets PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/bentopack>
)

target_link_libraries(BentoPackWidgets PUBLIC
    BentoPackCore
    Qt6::Widgets
)

install(TARGETS BentoPackCore BentoPackWidgets
    EXPORT BentoPackCoreTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR} COMPONENT bentopack
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR} COMPONENT bentopack
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} COMPONENT bentopack_dev
)
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/bentopack
    COMPONENT bentopack_dev
    FILES_MATCHING PATTERN "*.h"
)

# Ressources d'icône Windows
set(APP_EXTRA_SOURCES "")
if(WIN32)
    set(APP_EXTRA_SOURCES res/windows/BentoPack.rc)
endif()

# Exécutable principal BentoPack
qt_add_executable(${PROJECT_NAME}
    src/main.cpp
    ${APP_EXTRA_SOURCES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    BentoPackWidgets
    BentoPackCore
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "bentopack"
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

if(UNIX AND NOT APPLE)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E create_symlink "$<TARGET_FILE_NAME:${PROJECT_NAME}>" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/BentoPack"
        COMMENT "Creating BentoPack symlinks"
    )
endif()

if(LibGit2_FOUND)
    if(WIN32 AND LIBGIT2_DLL)
        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIBGIT2_DLL}" "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            COMMENT "Copying libgit2.dll to application directory"
        )
    endif()
endif()

if(WIN32 AND WINDEPLOYQT_EXECUTABLE)
    add_custom_target(deploy_windows_qt
        COMMAND ${CMAKE_COMMAND} -E env "PATH=${WINDEPLOYQT_DIR};$ENV{PATH}"
            "${WINDEPLOYQT_EXECUTABLE}"
            --compiler-runtime
            --no-translations
            --no-opengl-sw
            --include-plugins qoffscreen,qminimal,qwindows,qwebp,qsvg,qico,qjpeg,qgif
            "$<TARGET_FILE:${PROJECT_NAME}>"
        COMMENT "Deploying Qt and MinGW runtime dependencies via windeployqt"
    )
endif()

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Exécutable console bentopack-cli
add_executable(bentopack-cli
    src/cli/main_cli.cpp
)

target_link_libraries(bentopack-cli PRIVATE
    BentoPackCore
)

set_target_properties(bentopack-cli PROPERTIES
    OUTPUT_NAME "bentopack-cli"
    WIN32_EXECUTABLE FALSE
)

if (MINGW)
    target_link_options(bentopack-cli PRIVATE -mconsole)
endif()

if(LibGit2_FOUND)
    if(WIN32 AND LIBGIT2_DLL)
        add_custom_command(
            TARGET bentopack-cli POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIBGIT2_DLL}" "$<TARGET_FILE_DIR:bentopack-cli>"
            COMMENT "Copying libgit2.dll to CLI directory"
        )
    endif()
endif()

target_include_directories(bentopack-cli PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}
)

install(TARGETS ${PROJECT_NAME} bentopack-cli
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT bentopack
)

if(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
    add_custom_target(haiku_package
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/haiku_pkg
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --prefix ${CMAKE_BINARY_DIR}/haiku_pkg
        COMMAND package create -i ${CMAKE_BINARY_DIR}/generated/haiku.PackageInfo -C ${CMAKE_BINARY_DIR}/haiku_pkg ${CMAKE_BINARY_DIR}/${PROJECT_NAME}-${PROJECT_VERSION}-1-x86_64.hpkg
        DEPENDS ${PROJECT_NAME} bentopack-cli
        COMMENT "Creating Haiku HPKG package"
    )
endif()

