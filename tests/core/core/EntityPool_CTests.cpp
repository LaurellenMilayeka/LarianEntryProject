//
// Created by Matthew on 28/12/2026.
//

#include <catch2/catch_test_macros.hpp>

#include "../../../core/src/EntityPool.h"
#include "catch2/internal/catch_enforce.hpp"

TEST_CASE("EntityPool Create", "[Core]") {
    const Entity e1 = EntityPool::create();
    const Entity e2 = EntityPool::create();
    const Entity e3 = EntityPool::create();

    REQUIRE(e1.index == 0);
    REQUIRE(e2.index == 1);
    REQUIRE(e3.index == 2);
}

TEST_CASE("EntityPool Alive", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = {.index = 99, .generation = 0};

    REQUIRE(EntityPool::isAlive(e1));
    REQUIRE( ! EntityPool::isAlive(e2));
}

TEST_CASE("EntityPool Destroy", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    REQUIRE(EntityPool::isAlive(e1));
    REQUIRE(EntityPool::isAlive(e2));
    REQUIRE(EntityPool::isAlive(e3));

    EntityPool::destroy(e2);

    REQUIRE(EntityPool::isAlive(e1));
    REQUIRE( ! EntityPool::isAlive(e2));
    REQUIRE(EntityPool::isAlive(e3));

    REQUIRE_THROWS_AS(EntityPool::destroy(e2), std::logic_error);
}

TEST_CASE("EntityPool Reuse", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    REQUIRE(EntityPool::isAlive(e1));
    REQUIRE(e1.index == 0);
    REQUIRE(e1.generation == 0);

    REQUIRE(EntityPool::isAlive(e2));
    REQUIRE(e2.index == 1);
    REQUIRE(e2.generation == 0);

    REQUIRE(EntityPool::isAlive(e3));
    REQUIRE(e3.index == 2);
    REQUIRE(e3.generation == 0);

    EntityPool::destroy(e2);

    REQUIRE(EntityPool::isAlive(e1));
    REQUIRE( ! EntityPool::isAlive(e2));
    REQUIRE(EntityPool::isAlive(e3));

    Entity e4 = EntityPool::create();

    REQUIRE(EntityPool::isAlive(e4));
    REQUIRE(e4.index == 1);
    REQUIRE(e4.generation == 1);

    REQUIRE( ! EntityPool::isAlive(e2));
    REQUIRE(e2.index == 1);
    REQUIRE(e2.generation == 0);
}

TEST_CASE("EntityPool AliveCount", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    REQUIRE(EntityPool::aliveCount() == 3);

    Entity e4 = EntityPool::create();
    Entity e5 = EntityPool::create();
    Entity e6 = EntityPool::create();

    REQUIRE(EntityPool::aliveCount() == 6);

    EntityPool::destroy(e2);
    EntityPool::destroy(e5);

    REQUIRE(EntityPool::aliveCount() == 4);

    Entity e7 = EntityPool::create();
    Entity e8 = EntityPool::create();
    Entity e9 = EntityPool::create();

    REQUIRE(EntityPool::aliveCount() == 7);

    EntityPool::destroy(e3);
    EntityPool::destroy(e4);
    EntityPool::destroy(e8);
    EntityPool::destroy(e9);

    REQUIRE(EntityPool::aliveCount() == 3);

    // AVOIDWARNINGCOMPILEERRORS

    (void)e1;
    (void)e6;
    (void)e7;
}