//
// Created by Matthew on 28/12/2026.
//

#include <catch2/catch_test_macros.hpp>
#include <Entity.h>

TEST_CASE("Entity Setup", "[Core]") {
    // Test setup
    constexpr Entity test {.index=0, .generation=0};
    constexpr Entity test1 {.index=0, .generation=1};

    REQUIRE(!(test == test1));
}