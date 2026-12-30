//
// Created by Matthew on 28/12/2026.
//

#include "EntityPool.h"

#include <assert.h>
#include <stdexcept>

std::list<Entity> EntityPool::m_Pool = {};
std::list<Entity> EntityPool::m_FreeList = {};

Entity EntityPool::create() {
    static uint32_t indexCount = 0;

    if ( ! m_FreeList.empty()) {
        const Entity reuseEnt(m_FreeList.front().index, m_FreeList.front().generation);
        m_FreeList.pop_front();
        m_Pool.push_back(reuseEnt);
    } else {
        m_Pool.push_back({
                                .index = indexCount++,
                                .generation = 0
                                });
    }
    return m_Pool.back();
}

bool EntityPool::isAlive(Entity const& e) {
    auto it = std::ranges::find(m_Pool, e);
    return it != m_Pool.end();
}

void EntityPool::destroy(Entity const& e) {
    auto it = std::ranges::find(m_Pool, e);

    if (it == m_Pool.end()) {
        throw std::logic_error("Handle already destroyed or does not exist");
    }

    it->generation = it->generation + 1;
    m_FreeList.push_back(*it);
    m_Pool.erase(it);
}

uint32_t EntityPool::aliveCount() {
    return static_cast<uint32_t>(m_Pool.size());
}