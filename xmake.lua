-- Skin Loader: SFSE plugin built on CommonLibSF
-- Set up from the CommonLibSF plugin template (github.com/libxse/commonlibsf-template).
includes("lib/commonlibsf")

set_project("SkinLoader")
set_version("0.3.1")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

target("SkinLoader")
    add_rules("commonlibsf.plugin", {
        name = "SkinLoader",
        author = "RevJimJones",
        description = "Adds weapon skins from drop-in Skin Loader packs"
    })

    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")
