#ifndef CHARACTER_DATA_HPP
#define CHARACTER_DATA_HPP

#include <cstdint>
#include <cstddef>
#include <vector>

namespace CharacterData {
    struct Hitbox {
        int32_t top {};
        int32_t left {};
        int32_t bottom {};
        int32_t right {};
    };

    // Constructor for HitboxGroup could use a custom allocator
    struct HitboxGroup {
        int32_t StartFrame { 0 };
        int32_t Duration { 1 };
        std::vector<Hitbox> Hitboxes {};

        bool IsActiveOnFrame(int32_t frame) {
            return (frame >= StartFrame) && (frame < (StartFrame + Duration));
        }
    };

    // Constructor for ActionProperties could use a custom allocator
    struct ActionProperties {
        int32_t Duration { 0 };
        std::vector<HitboxGroup> VulnerableHitboxGroups {};
        std::vector<HitboxGroup> AttackHitboxGroups {};
    };

    // Constructor for CharacterProperties could use a custom allocator
    struct CharacterProperties {
        int32_t MaxHealth { 10000 };
        std::vector<ActionProperties> Actions {};
    };
}



#endif // CHARACTER_DATA_HPP
