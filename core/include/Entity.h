//
// Created by Matthew on 28/12/2026.
//

#ifndef LARIANENTRYPROJECT_ENTITY_H
#define LARIANENTRYPROJECT_ENTITY_H

using Entity = struct e {
    uint32_t index;
    uint32_t generation;

    bool operator==(const e&) const = default;
};

#endif //LARIANENTRYPROJECT_ENTITY_H
