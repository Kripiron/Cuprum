from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMakeToolchain

class CuprumRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps"

    def requirements(self):
        self.requires("doctest/2.5.3")
        self.requires("zlib/1.4")

    def generate(self):
        tc = CMakeToolchain(self, generator="Ninja")
        tc.variables["CMAKE_C_COMPILER"]   = "clang"
        tc.variables["CMAKE_CXX_COMPILER"] = "clang++"
        tc.generate()

    def layout(self):
        cmake_layout(self)
