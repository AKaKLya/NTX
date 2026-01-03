workspace "NTX"
	architecture "x64"
	startproject "Sandbox"
	staticruntime "Off"
	configurations
	{
		"Debug",
		"Release",
		"Dist"
	}

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

-- Include directories relative to root folder (solution directory)
IncludeDir = {}
IncludeDir["ImGui"] = "NTX/vendor/imgui"
IncludeDir["assimp"] = "NTX/vendor/assimp"
IncludeDir["DirectXTK"] = "packages/directxtk_desktop_win10.2025.10.28.2/include"

group "Dependencies"
	include "NTX/vendor/imgui"

group ""

project "NTX"
	location "NTX"
	kind "StaticLib"
	language "C++"
	cppdialect "C++20"
	staticruntime "off"
	buildoptions { "/utf-8" }
	targetdir ("bin/" .. outputdir .. "/")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	pchheader "ntxpch.h"
	pchsource "NTX/src/NTX/ntxpch.cpp"

	
	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp",
		"%{prj.name}/src/**.hlsl",
		"%{prj.name}/src/**.hlsli"
	}

	defines
	{
		"_CRT_SECURE_NO_WARNINGS"
	}

	includedirs
	{
		"%{prj.name}/src",
		"%{prj.name}/src/NTX",
		"%{prj.name}/vendor/spdlog/include",
		"%{IncludeDir.ImGui}",
		"%{IncludeDir.DirectXTK}" ,
		"%{IncludeDir.assimp}"
	}

	links 
	{ 
		"ImGui",
		"d3d11.lib",
		"dxgi.lib",
		"d3dcompiler.lib",
		"dxguid.lib"
	}


	filter "files:**VS.hlsl"
		shadertype "Vertex"
		shadermodel "5.0"
		shaderobjectfileoutput("$(OutDir)shaders/%%(Filename).cso")

	filter "files:**PS.hlsl"
		shadertype "Pixel"
		shadermodel "5.0"
		shaderobjectfileoutput("$(OutDir)shaders/%%(Filename).cso")

	filter "system:windows"
		systemversion "latest"

	filter "configurations:Debug"
		defines "NTX_DEBUG"
		runtime "Debug"
		symbols "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Debug" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }

	filter "configurations:Release"
		defines "NTX_RELEASE"
		runtime "Release"
		optimize "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Release" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }

	filter "configurations:Dist"
		defines "NTX_DIST"
		runtime "Release"
		optimize "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Release" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }
		
project "Sandbox"
	location "Sandbox"
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++20"
	staticruntime "off"
	buildoptions { "/utf-8" }
	targetdir ("bin/" .. outputdir .. "/")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	debugdir ("bin/" .. outputdir .. "/")

	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp",
		"%{prj.name}/src/**.hlsl",
		"%{prj.name}/src/**.hlsli"
	}

	includedirs
	{
		"NTX/vendor/spdlog/include",
		"NTX/src",
		"NTX/src/NTX",
		"NTX/vendor",
		"%{IncludeDir.DirectXTK}",
		"%{IncludeDir.assimp}"
	}

	links
	{
		"NTX",
		"d3d11.lib",
		"dxgi.lib",
		"d3dcompiler.lib",
		"dxguid.lib",
		"ImGui"
	}


	filter "files:**VS.hlsl"
		shadertype "Vertex"
		shadermodel "5.0"
		shaderobjectfileoutput("$(OutDir)shaders/%%(Filename).cso")

	filter "files:**PS.hlsl"
		shadertype "Pixel"
		shadermodel "5.0"
		shaderobjectfileoutput("$(OutDir)shaders/%%(Filename).cso")

	filter "system:windows"
		systemversion "latest"

	filter "configurations:Debug"
		defines "NTX_DEBUG"
		runtime "Debug"
		symbols "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Debug" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }
	filter "configurations:Release"
		defines "NTX_RELEASE"
		runtime "Release"
		optimize "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Release" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }
	filter "configurations:Dist"
		defines "NTX_DIST"
		runtime "Release"
		optimize "on"
		libdirs { "packages/directxtk_desktop_win10.2025.10.28.2/native/lib/x64/Release" }
		links { "DirectXTK.lib" }
		buildoptions { "/MDd" }