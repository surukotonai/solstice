//
// Created by vastrakai on 11/14/2024.
//

#include "NoRender.hpp"

std::vector<unsigned char> whatisthis = { 0x90,0x90,0x90,0x90,0x90 };
DEFINE_PATCH_FUNC(NoRender::patchOverlay, SigManager::Unknown_renderBlockOverlay, whatisthis);

std::vector<unsigned char> whatthisis2 = { 0x30 };
DEFINE_PATCH_FUNC(NoRender::patchFireRender, SigManager::UnKnown_renderFireOverlay, whatthisis2);

void NoRender::onEnable()
{
    patchOverlay(mNoBlockOverlay.mValue);
    patchFireRender(mNoFire.mValue);
}

void NoRender::onDisable()
{
    patchOverlay(false);
    patchFireRender(false);
}
