//
// Created by vastrakai on 7/5/2024.
//

#include "GameMode.hpp"

float GameMode::getDestroyRate(const Block& block) // inlined by fuckin clang
{
    static uintptr_t func = SigManager::GameMode_getDestroyRate;
    return MemUtils::callFastcall<float, Actor*, const Block&>(func, mPlayer, block);
}

bool GameMode::baseUseItem(ItemStack* itemStack)
{
    if (!itemStack) return false;
    static uintptr_t func = SigManager::GameMode_baseUseItem;
    return MemUtils::callFastcall<bool, GameMode*, ItemStack*, int>(func, this, itemStack, 0);
}
