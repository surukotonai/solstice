//
// Created by vastrakai on 7/22/2024.
//

#include "NoCameraClip.hpp"

#include <Features/Events/LookInputEvent.hpp>
#include <SDK/Minecraft/ClientInstance.hpp>
#include <SDK/Minecraft/Actor/Actor.hpp>
std::vector<unsigned char> patchbyte = {
    0xc3
};

DEFINE_PATCH_FUNC(patchcameraclip, SigManager::MinecraftCamera_unk, patchbyte);

void NoCameraClip::onEnable()
{
    patchcameraclip(true);
}

void NoCameraClip::onDisable()
{
    patchcameraclip(false);
}