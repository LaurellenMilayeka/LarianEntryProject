//
// Created by Matthew on 28/12/2026.
//

#include <iostream>
#include <catch2/catch_test_macros.hpp>

#include "../../../core/src/EntityPool.h"
#include "catch2/internal/catch_enforce.hpp"

TEST_CASE("EntityPool Create", "[Core]") {
    const Entity e1 = EntityPool::create();
    const Entity e2 = EntityPool::create();
    const Entity e3 = EntityPool::create();

    std::cout << "Created entity e1 with e1.index = " << e1.index << " and e1.generation = " << e1.generation << "\n";
    std::cout << "Performing test e1.index == 0 (Expected result : true)... ";
    REQUIRE(e1.index == 0);
    std::cout << "PASSED" << "\n";

    std::cout << "Created entity e2 with e2.index = " << e2.index << " and e2.generation = " << e2.generation << "\n";
    std::cout << "Performing test e2.index == 1 (Expected result : true)... ";
    REQUIRE(e2.index == 1);
    std::cout << "PASSED" << "\n";

    std::cout << "Created entity e3 with e3.index = " << e3.index << " and e3.generation = " << e3.generation << "\n";
    std::cout << "Performing test e3.index == 2 (Expected result : true)... ";
    REQUIRE(e3.index == 2);
    std::cout << "PASSED" << "\n";
}

TEST_CASE("EntityPool Alive", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = {.index = 99, .generation = 0};

    std::cout << "Created entity e1 with e1.index = " << e1.index << " and e1.generation = " << e1.generation << "\n";
    std::cout << "Created entity e2 with e2.index = " << e2.index << " and e2.generation = " << e2.generation << "\n";
    std::cout << "e2 is not registered in the pool and should return false on isAlive" << "\n";
    std::cout << "Performing test e1 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e1));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : false)... ";
    REQUIRE( ! EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";
}

TEST_CASE("EntityPool Destroy", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    std::cout << "Created entity e1 with e1.index = " << e1.index << " and e1.generation = " << e1.generation << "\n";
    std::cout << "Created entity e2 with e2.index = " << e2.index << " and e2.generation = " << e2.generation << "\n";
    std::cout << "Created entity e3 with e3.index = " << e3.index << " and e3.generation = " << e3.generation << "\n";

    std::cout << "All entities are created and should return true on isAlive()" << "\n";

    std::cout << "Performing test e1 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e1));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e3 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e3));
    std::cout << "PASSED" << "\n";

    std::cout << "Destroying entity e2 and clearing it from the pool list... ";
    EntityPool::destroy(e2);
    std::cout << "DONE" << "\n";

    std::cout << "Rerunning the same isAlive() check. This time, e2 should return false on isAlive()" << "\n";

    std::cout << "Performing test e1 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e1));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : false)... ";
    REQUIRE( ! EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e3));
    std::cout << "PASSED" << "\n";

    std::cout << "Testing misuse case 'Double destroy or destroy non existent entity' (Expected result : logic_error exception)... ";
    REQUIRE_THROWS_AS(EntityPool::destroy(e2), std::logic_error);
    std::cout << "PASSED" << "\n";
}

TEST_CASE("EntityPool Reuse", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    std::cout << "Created entity e1 with e1.index = " << e1.index << " and e1.generation = " << e1.generation << "\n";
    std::cout << "Created entity e2 with e2.index = " << e2.index << " and e2.generation = " << e2.generation << "\n";
    std::cout << "Created entity e3 with e3.index = " << e3.index << " and e3.generation = " << e3.generation << "\n";

    std::cout << "All entities are created and should return true on isAlive()" << "\n";

    std::cout << "Performing test e1 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e1));
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e1 index (Expected 0)... ";
    REQUIRE(e1.index == 0);
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e1 generation (Expected 0)... ";
    REQUIRE(e1.generation == 0);
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e2 index (Expected 1)... ";
    REQUIRE(e2.index == 1);
    std::cout << "PASSED" << "\n";
    std::cout << "Checking e2 generation (Expected 0)...";
    REQUIRE(e2.generation == 0);
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e3 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e3));
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e3 index (Expected 2)... ";
    REQUIRE(e3.index == 2);
    std::cout << "PASSED" << "\n";
    std::cout << "Checking e3 generation (Expected 0)... ";
    REQUIRE(e3.generation == 0);
    std::cout << "PASSED" << "\n";

    std::cout << "Destroying entity e2 and clearing it from the pool... ";
    EntityPool::destroy(e2);
    std::cout << "DONE" << "\n";

    std::cout << "Performing test e1 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e1));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : false)... ";
    REQUIRE( ! EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e3 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e3));
    std::cout << "PASSED" << "\n";

    std::cout << "Created entity e1 with e1.index = " << e1.index << " and e1.generation = " << e1.generation << "\n";
    Entity e4 = EntityPool::create();

    std::cout << "Performing test e4 isAlive() (Expected result : true)... ";
    REQUIRE(EntityPool::isAlive(e4));
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e4 index (Expected 1)... ";
    REQUIRE(e4.index == 1);
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e4 generation (Expected 1)... ";
    REQUIRE(e4.generation == 1);
    std::cout << "PASSED" << "\n";

    std::cout << "Performing test e2 isAlive() (Expected result : false)... ";
    REQUIRE( ! EntityPool::isAlive(e2));
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e2 index (Expected 1)... ";
    REQUIRE(e2.index == 1);
    std::cout << "PASSED" << "\n";

    std::cout << "Checking e2 generation (Expected 0)... ";
    REQUIRE(e2.generation == 0);
    std::cout << "PASSED" << "\n";
}

TEST_CASE("EntityPool AliveCount", "[Core]") {
    Entity e1 = EntityPool::create();
    Entity e2 = EntityPool::create();
    Entity e3 = EntityPool::create();

    std::cout << "Created 3 entities" << "\n";

    std::cout << "Checking aliveCount() (Expected 3)... ";
    REQUIRE(EntityPool::aliveCount() == 3);
    std::cout << "PASSED" << "\n";

    Entity e4 = EntityPool::create();
    Entity e5 = EntityPool::create();
    Entity e6 = EntityPool::create();

    std::cout << "Created 3 more entities" << "\n";

    std::cout << "Checking aliveCount() (Expected 6)... ";
    REQUIRE(EntityPool::aliveCount() == 6);
    std::cout << "PASSED" << "\n";

    std::cout << "Destroying 2 entities" << "\n";
    EntityPool::destroy(e2);
    EntityPool::destroy(e5);

    std::cout << "Checking aliveCount() (Expected 4)... ";
    REQUIRE(EntityPool::aliveCount() == 4);
    std::cout << "PASSED" << "\n";

    std::cout << "Creating 3 more entities" << "\n";
    Entity e7 = EntityPool::create();
    Entity e8 = EntityPool::create();
    Entity e9 = EntityPool::create();

    std::cout << "Checking aliveCount() (Expected 7)... ";
    REQUIRE(EntityPool::aliveCount() == 7);
    std::cout << "PASSED" << "\n";

    std::cout << "Destroying 4 more entities" << "\n";
    EntityPool::destroy(e3);
    EntityPool::destroy(e4);
    EntityPool::destroy(e8);
    EntityPool::destroy(e9);

    std::cout << "Checking aliveCount() (Expected 3)... ";
    REQUIRE(EntityPool::aliveCount() == 3);
    std::cout << "PASSED" << "\n";

    // AVOIDWARNINGCOMPILEERRORS

    (void)e1;
    (void)e6;
    (void)e7;
}