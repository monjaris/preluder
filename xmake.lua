--- PROJECT
set_project("preluder")
add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate")
set_languages("c++23")


--- CONFIG
add_includedirs("include/")
add_cxxflags(
    "-fno-exceptions", "-fno-rtti",
    "-Wall", "-Wextra", "-Wshadow",
    "-Wundef", "-Wcast-align", "-Woverflow"
)


--- TARGETS
target("preluder")
    set_kind("headeronly")
    set_languages("c++20")

    add_headerfiles("include/(preluder/**.hpp)")

target_end()


function test(name)
    target(name)
    set_languages("c++23")
    add_files("test/" .. name .. ".cpp")
    add_deps("preluder")
    after_build(function(target)
        os.cp(target:targetfile(), "$(projectdir)/" .. target:name() .. "." .. get_config("mode"))
    end)
end

test("types")
test("typeutils")
test("allocator")
test("copy")
test("lifetime")
