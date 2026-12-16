//
// Created by vastrakai on 7/5/2024.
//

#include "PacketUtils.hpp"

#include <Hook/Hooks/NetworkHooks/PacketReceiveHook.hpp>
#include <SDK/Minecraft/ClientInstance.hpp>
#include <SDK/Minecraft/Actor/Actor.hpp>
#include <SDK/Minecraft/Inventory/PlayerInventory.hpp>
#include <SDK/Minecraft/Network/LoopbackPacketSender.hpp>
#include <SDK/Minecraft/Network/MinecraftPackets.hpp>
#include <SDK/Minecraft/Network/Packets/MobEquipmentPacket.hpp>
#include <SDK/Minecraft/Network/Packets/TextPacket.hpp>

void PacketUtils::spoofSlot(int slot, bool bypassHook)
{
    auto player = ClientInstance::get()->getLocalPlayer();
    auto mep = MinecraftPackets::createPacket<MobEquipmentPacket>();

    auto itemStack = player->getSupplies()->getContainer()->getItem(slot);

    mep->mRuntimeId = player->getRuntimeID();
    mep->mItem = NetworkItemStackDescriptor(*itemStack);
    mep->mSlot = slot;
    mep->mSelectedSlot = slot;
    mep->mContainerId = MobEquipmentPacket::ContainerID::Inventory;
    mep->mContainerIdByte = static_cast<unsigned char>(MobEquipmentPacket::ContainerID::Inventory);
    mep->mSelectedSlotByte = static_cast<unsigned char>(slot);
    mep->mSlotByte = static_cast<unsigned char>(slot);
    if(bypassHook) ClientInstance::get()->getPacketSender()->sendToServer(mep.get());
    else ClientInstance::get()->getPacketSender()->send(mep.get());
}

std::shared_ptr<MobEquipmentPacket> PacketUtils::createMobEquipmentPacket(int slot)
{
    auto player = ClientInstance::get()->getLocalPlayer();
    auto mep = MinecraftPackets::createPacket<MobEquipmentPacket>();

    auto itemStack = player->getSupplies()->getContainer()->getItem(slot);

    mep->mRuntimeId = player->getRuntimeID();
    mep->mItem = NetworkItemStackDescriptor(*itemStack);
    mep->mSlot = slot;
    mep->mSelectedSlot = slot;
    mep->mContainerId = MobEquipmentPacket::ContainerID::Inventory;
    mep->mContainerIdByte = static_cast<unsigned char>(MobEquipmentPacket::ContainerID::Inventory);
    mep->mSelectedSlotByte = static_cast<unsigned char>(slot);
    mep->mSlotByte = static_cast<unsigned char>(slot);

    return mep;
}

void PacketUtils::sendToSelf(const std::shared_ptr<Packet>& packet)
{
    PacketReceiveHook::handlePacket(packet);
}

void PacketUtils::queueSend(std::shared_ptr<Packet> packet, bool bypassHook)
{
    BaseTickHook::mQueuedPackets.emplace_back(packet, bypassHook);
}
/*
wait le vi l alalla mi n an na nanan
*/
struct thinking {
    uint8_t     flag;                    // +0x00
    uint8_t     _pad0[7];
    std::string s1;                      // +0x08 salt
    std::string s2;                      // +0x28 x u i d or se nennddniddidiiirir
    std::string s3;                      // +0x48 keyid?
    std::string s4;                      // +0x68 msg id
    std::string e1;                      // +0x88 msg
    std::optional<std::string> redacted; // +0xA8 filted msg flag=0xC8
    uint8_t     bD0;                     // +0xD0 what is this
    uint8_t     _pad1[7];
    std::string s5;                      // +0xD8 signature
    uint64_t    qF8;                     // +0xF8
    std::string s6;                      // +0x100 author name
    uint16_t    w120;                    // +0x120 bit0=1 = fail
    uint8_t     _tail[6];                // +0x122
};
void PacketUtils::sendChatMessage(std::string msg)
{
    auto player = ClientInstance::get()->getLocalPlayer();
    if (!player || msg.empty()) return;

    void* client = *(void**)((uintptr_t)ClientInstance::get()->getMinecraftGame() + 0x9F0);
    if (!client) {
        return;
    }


    std::function<void(thinking)> cb =
        [](thinking t)
        {
            if ((t.w120 & 1) || t.s5.empty()) {
                spdlog::error("sign fail");
                return;
            }

            auto pkt = MinecraftPackets::createPacket<TextPacket2>();
            pkt->mKeyID = t.s3;
            pkt->mXuid = t.s2;
            pkt->mMessageID = t.s4;
            pkt->mMessage = t.e1;
            pkt->mFilteredMessage = t.redacted.value_or("");
            pkt->mAuthor = t.s6;
            pkt->mSignature = t.s5;

            if (auto* sender = ClientInstance::get()->getPacketSender())
                sender->sendToServer(pkt.get());

        };

    std::string mg = msg;
    std::string a = ClientInstance::get()->getMinecraftGame()->getxuid();

    MemUtils::callFastcall<void, void*, char, std::string*, std::string*, void*>(SigManager::ManagedChatClient_signMessageAsync, client, (char)0, &a, &mg, &cb);
}