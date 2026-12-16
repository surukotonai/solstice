#pragma once
//
// Created by vastrakai on 11/10/2024.
//
#include <Hook/Hook.hpp>

class getCarriedItemHook : public Hook
{
public:
    getCarriedItemHook() : Hook()
    {
        mName = "Actor::getCarriedItem";
    }
    static std::unique_ptr<Detour> mDetour;

    static class ItemStack* ongetCarriedItem(class Actor* _this);
    void init() override;
};