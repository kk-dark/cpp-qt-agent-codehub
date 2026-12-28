#pragma once

#include <cstddef>
#include <exception>
#include <iostream>
#include <string_view>

namespace codehub::test {

/// @brief 描述一个可独立执行的测试行为。
struct TestCase final {
    std::string_view name;
    bool (*run)();
};

/// @brief 运行测试列表，并输出可定位的通过或失败信息。
/// @param tests 待运行的测试行为列表。
/// @return 全部通过时返回 0，否则返回 1。
inline int run_tests(const TestCase *tests, const std::size_t count) {
    for (std::size_t index = 0; index < count; ++index) {
        try {
            if (!tests[index].run()) {
                std::cerr << "[FAIL] " << tests[index].name << " returned false\n";
                return 1;
            }
        } catch (const std::exception &error) {
            std::cerr << "[FAIL] " << tests[index].name << ": " << error.what() << '\n';
            return 1;
        } catch (...) {
            std::cerr << "[FAIL] " << tests[index].name << ": unknown exception\n";
            return 1;
        }
        std::cout << "[PASS] " << tests[index].name << '\n';
    }
    return 0;
}

} // namespace codehub::test
