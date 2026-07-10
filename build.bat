@echo off
REM OpenGL Project Build Script

REM Dependency directories.
REM Override any of these by setting the environment variable before running,
REM e.g.  set GLFW_DIR=C:/libs/glfw  &  build.bat
if not defined GLFW_DIR set GLFW_DIR=D:/OPENGL-Projects/glfw-3.4.bin.WIN64
if not defined GLAD_DIR set GLAD_DIR=D:/OPENGL-Projects/glad/glad
REM GLM include directory
if not defined GLM_DIR set GLM_DIR=D:/OPENGL-Projects/glm/glm

if not defined FREETYPE_DIR set FREETYPE_DIR=D:/OPENGL-Projects/freetype-2.14.2/freetype-2.14.2
set FREETYPE_INCLUDE=%FREETYPE_DIR%/include
set FREETYPE_LIB=%FREETYPE_DIR%/objs/.libs

REM Project source dirs, resolved relative to this script's location.
set ROOT=%~dp0
set CAMERA=%ROOT%camera
set PHYSICS=%ROOT%Physics
set RESOURCES=%ROOT%resources
set SHADERS=%ROOT%shaders
set TRANSFORMATIONS=%ROOT%transformations
set UI=%ROOT%ui
set UTILS=%ROOT%utils
set WORLD=%ROOT%world
set TEXT=%ROOT%text
set ENGINE=%ROOT%engine

REM Camera subdirectories
set INPUTS=%CAMERA%/inputs

REM Resources subdirectories
set SHAPES=%RESOURCES%/shapes
set SHAPES_2D=%SHAPES%/2d_shapes
set SHAPES_3D=%SHAPES%/3d_shapes

REM Shaders subdirectories
set SHADERS_CREATE=%SHADERS%/create
set SHADERS_LISTS=%SHADERS%/lists

REM Transformations subdirectories
set PROJECTIONS=%TRANSFORMATIONS%/projections

REM UI subdirectories
set UI_COMPONENTS=%UI%/components
set UI_SUBSYSTEMS=%UI%/subsystems

REM World subdirectories
set WORLD_SUBSYSTEMS=%WORLD%/subsystems





REM .cpp files to compile
set _ENGINE=%ENGINE%/engine.cpp

set BUTTON=%UI_COMPONENTS%/button.cpp
set DIALOG_BOX=%UI_COMPONENTS%/dialog_box.cpp
set TEXT_BOX=%UI_COMPONENTS%/text_box.cpp

set BUTTON_SYSTEM=%UI_SUBSYSTEMS%/button_system.cpp
set DIALOGBOX_SYSTEM=%UI_SUBSYSTEMS%/dialogbox_system.cpp
set TEXTBOX_SYSTEM=%UI_SUBSYSTEMS%/textbox_system.cpp

set _UI=%UI%/ui.cpp
set UI_HANDLER=%UI%/ui_handler.cpp
set UI_SYSTEM=%UI%/ui_system.cpp


set GENERATE_ATRIBUTE_OBJECTS=%UTILS%/generate_attribute_objects.cpp

set _WORLD=%WORLD%/world.cpp
set WORLD_HANDLER=%WORLD%/world_handler.cpp


set FLOOR_SYSTEM=%WORLD_SUBSYSTEMS%/floor_system.cpp
set SPHERE_SYSTEM=%WORLD_SUBSYSTEMS%/sphere_system.cpp
set CUBOID_SYSTEM=%WORLD_SUBSYSTEMS%/cuboid_system.cpp

set MAIN_SYSTEM=%RESOURCES%/main_system.cpp
set FLOOR=%RESOURCES%/floor.cpp
set SPHERE=%SHAPES_3D%/sphere.cpp
set CUBOID=%SHAPES_3D%/cuboid.cpp
set RECTANGLE=%SHAPES_2D%/rectangle.cpp
set GENERATE=%SHADERS_CREATE%/generate.cpp

set _PHYSICS=%PHYSICS%/physics.cpp
set PHYSICS_SYSTEM=%PHYSICS%/physics_system.cpp

set _CAMERA=%CAMERA%/camera.cpp

set TEXT_RENDERER=%TEXT%/text_renderer.cpp 
set ATLAS_TEXT=%TEXT%/text_atlas.cpp


echo Building OpenGL project...

g++ -I"%GLFW_DIR%/include" -I"%GLAD_DIR%/include" -I"%GLM_DIR%" -I"%FREETYPE_INCLUDE%" -L"%GLFW_DIR%/lib-mingw-w64" -L"%FREETYPE_LIB%" -o main.exe   main.cpp %BUTTON% %DIALOG_BOX% %TEXT_BOX% %BUTTON_SYSTEM% %DIALOGBOX_SYSTEM% %TEXTBOX_SYSTEM% %_UI% %UI_HANDLER% %UI_SYSTEM% %GENERATE_ATRIBUTE_OBJECTS% %_WORLD% %WORLD_HANDLER% %FLOOR_SYSTEM% %SPHERE_SYSTEM% %CUBOID_SYSTEM% %MAIN_SYSTEM% %FLOOR% %SPHERE% %CUBOID% %RECTANGLE% %GENERATE% %_PHYSICS% %PHYSICS_SYSTEM% %_CAMERA% %TEXT_RENDERER% %ATLAS_TEXT% %_ENGINE% "%GLAD_DIR%/src/gl.c" -lfreetype -lglfw3 -lopengl32 -lgdi32

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
) else (
    echo Build failed!
)
