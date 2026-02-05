# CMakeList.txt : CMake project for ImGuiTemplateDirectX, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("ImGuiTemplateDirectX")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(fmt CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(implot CONFIG REQUIRED)
find_package(directx-headers CONFIG REQUIRED)
find_package(directxmath CONFIG REQUIRED)
find_package(directx-dxc CONFIG REQUIRED)
find_package(directxtk12 CONFIG REQUIRED)

# Add source to this project's executable.
add_executable (ImGuiTemplateDirectX "ImGuiTemplateDirectX.cpp" "ImGuiTemplateDirectX.h")

add_library(dx12 INTERFACE)
target_link_libraries(dx12 INTERFACE d3d12.lib dxgi.lib d3dcompiler.lib)

target_link_libraries(ImGuiTemplateDirectX PUBLIC dx12)
target_link_libraries(ImGuiTemplateDirectX PRIVATE fmt::fmt)
target_link_libraries(ImGuiTemplateDirectX PRIVATE imgui::imgui)
target_link_libraries(ImGuiTemplateDirectX PRIVATE implot::implot)
target_link_libraries(ImGuiTemplateDirectX PRIVATE Microsoft::DirectX-Headers)
target_link_libraries(ImGuiTemplateDirectX PRIVATE Microsoft::DirectXMath)
target_link_libraries(ImGuiTemplateDirectX PRIVATE Microsoft::DirectXShaderCompiler)
target_link_libraries(ImGuiTemplateDirectX PRIVATE Microsoft::DirectXTK12)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ImGuiTemplateDirectX PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
