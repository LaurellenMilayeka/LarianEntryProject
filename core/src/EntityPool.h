//
// Created by Matthew on 28/12/2026.
//

#ifndef LARIANENTRYPROJECT_ENTITYPOOL_H
#define LARIANENTRYPROJECT_ENTITYPOOL_H

#include <cstdint>
#include <list>

#include "Entity.h"


class EntityPool {
    static std::list<Entity> m_Pool;
    static std::list<Entity> m_FreeList;

public:

    static Entity const& create();
    static bool isAlive(Entity const& e);
    static void destroy(Entity const& e);
    static uint32_t aliveCount();
};


#endif //LARIANENTRYPROJECT_ENTITYPOOL_H