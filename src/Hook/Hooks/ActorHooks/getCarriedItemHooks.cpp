//
// Created by vastrakai on 11/10/2024.
//

#include "getCarriedItemHooks.hpp"

std::unique_ptr<Detour> getCarriedItemHook::mDetour;

ItemStack* getCarriedItemHook::ongetCarriedItem(Actor* _this)
{
    static auto adr =  SigManager::ItemInHandRenderer_renderItem;
    auto original = mDetour->getOriginal<&getCarriedItemHook::ongetCarriedItem>();
    if ((uintptr_t)_ReturnAddress() == adr) {
        if (_this == ClientInstance::get()->getLocalPlayer()) {
            return _this->getSupplies()->getContainer()->getItem(_this->getSupplies()->getmInHandSlot());
        }
    }
    return original(_this);

}

void getCarriedItemHook::init()
{
    mDetour = std::make_unique<Detour>("Actor::getCarriedItem", reinterpret_cast<void*>(SigManager::Actor_getCarriedItem), &getCarriedItemHook::ongetCarriedItem);
}
