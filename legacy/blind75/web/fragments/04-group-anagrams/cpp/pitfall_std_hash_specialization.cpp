// PITFALL SNIPPET (wrong on purpose): specializing std::hash for a key built
// entirely from std types. [namespace.std] allows a program to specialize a
// standard-library template only when the specialization depends on at least
// one program-defined type. This is ill-formed, no diagnostic required, so it
// typically compiles and appears to work, which is exactly the danger.
#include <array>
#include <cstddef>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

template <>
struct std::hash<std::array<int, 26>> {           // the bug: no program-defined type involved
    std::size_t operator()(const std::array<int, 26>& a) const noexcept {
        std::size_t h = 0;
        for (const int x : a) h = h * 31 + x;
        return h;
    }
};

int main() {
    std::unordered_map<std::array<int, 26>, std::vector<std::string>> groups;
    std::array<int, 26> a{};
    groups[a].push_back("");
    return 0;
}
