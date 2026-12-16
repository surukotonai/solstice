//
// Created by vastrakai on 6/28/2024.
//

#pragma once

#include <vector>
#include "Packet.hpp"
#include <SDK/Minecraft/MinecraftGame.hpp>
#include <SDK/Minecraft/ClientInstance.hpp>

enum class TextPacketType : unsigned char {
    Raw = 0x0,
    Chat = 0x1,
    Translate = 0x2,
    Popup = 0x3,
    JukeboxPopup = 0x4,
    Tip = 0x5,
    SystemMessage = 0x6,
    Whisper = 0x7,
    Announcement = 0x8,
    TextObjectWhisper = 0x9,
    TextObject = 0xA,
    TextObjectAnnouncement = 0xB,
    null = 255
};


class TextPacket : public Packet { 
public:
    static const PacketID ID = PacketID::Text;

    struct AuthorAndMessage {
        TextPacketType mType;
        std::string mAuthor;
        std::string mMessage;
    };

    struct MessageAndParams {
        TextPacketType mType;
        std::string mMessage;
        std::vector<std::string> mParams;
    };

    struct MessageOnly {
        TextPacketType mType;
        std::string mMessage;
    };

    bool mLocalize;
    std::string mXuid;
    std::string mPlatform;
    std::optional<std::string> mFilteredMessage;
    std::variant<MessageOnly, AuthorAndMessage, MessageAndParams> mBody;


    void Messeage(Actor* player,std::string msgs) {
        
        mLocalize = false;
        mXuid = ClientInstance::get()->getMinecraftGame()->getxuid();
        mBody = AuthorAndMessage{ TextPacketType::Chat ,player->getLocalName(), msgs };
        //Type = TextPacketType::Chat;
        //Source = player->getLocalName();
        //msg = msgs;
       
    }
    
    TextPacketType gettype() {
        switch (mBody.index()) {
        case 0: {
            return std::get<0>(mBody).mType;
        }
        case 1: {
            return std::get<1>(mBody).mType;
        }
        case 2: {
            return std::get<2>(mBody).mType;
        }
        }

        return TextPacketType::null;
    }

    std::string getMessage() {
        switch (mBody.index()) {
        case 0: {
            return std::get<0>(mBody).mMessage;
        }
        case 1: {
            return std::get<1>(mBody).mMessage;
        }
        case 2: {
            return std::get<2>(mBody).mMessage;
        }
        }

        return "";
    }
    std::string getSource()
    {
        if (mBody.index() == 1) {
            return std::get<1>(mBody).mAuthor;
        }
    }
};
/*
i dont know about this. wait  levi l a m i na
*/


class TextPacket2 : public Packet { 
public:
    static const PacketID ID = PacketID::Text2;
    CLASS_FIELD(std::string, mKeyID, 0x30); //guess name
    CLASS_FIELD(std::string, mXuid, 0x50);
    CLASS_FIELD(std::string, mMessageID, 0x70); //guess name 2
    CLASS_FIELD(std::string, mMessage, 0x90);
    CLASS_FIELD(std::string, mFilteredMessage, 0xB0);
    CLASS_FIELD(std::string, mAuthor, 0xD0);
    CLASS_FIELD(std::string, mSignature, 0xF0);
    CLASS_FIELD(std::string, mOptStr, 0x110);  // flag? +0x130
    // variant? maybe un us se d ddddd
    CLASS_FIELD(std::string, mBodyStr1, 0x138); // flag +0x158
    CLASS_FIELD(std::string, mBodyStr2, 0x160); // flag +0x180
    CLASS_FIELD(std::string, mBodyStr3, 0x188); // flag 0x1A8
    CLASS_FIELD(std::string, mBodyStr4, 0x1B0); // flag +0x1D0
    CLASS_FIELD(uint64_t, mBodyIndex, 0x1D8);
    CLASS_FIELD(uint32_t, mMode, 0x1E0);// ctor 5
    std::string to_string() {
        std::string r{};

        r += "mKeyID: " + mKeyID + "\n";
        r += "mXuid: " + mXuid + "\n";
        r += "mMessageID: " + mMessageID + "\n";
        r += "mMessage: " + mMessage + "\n";
        r += "mFilteredMessage: " + mFilteredMessage + "\n";
        r += "mAuthor: " + mAuthor + "\n";
        r += "mSignature: " + mSignature + "\n";
        r += "mOptStr: " + (((char)this + 0x130 == 1) ? mOptStr : "NULL") + "\n";
        r += "mBodyStr1: " + (((char)this + 0x1D8 == 1 && (char)this + 0x158 == 1) ? mBodyStr1 : "NULL") + "\n";
        r += "mBodyStr2: " + (((char)this + 0x180 == 1) ? mBodyStr2 : "NULL") + "\n";
        r += "mBodyStr3: " + (((char)this + 0x1A8 == 1) ? mBodyStr3 : "NULL") + "\n";
        r += "mBodyStr4: " + (((char)this + 0x1D0 == 1) ? mBodyStr4 : "NULL") + "\n";
        r += "mBodyIndex: " + std::to_string(mBodyIndex) + "\n";
        r += "mMode: " + std::to_string(mMode) + "\n";
        return r;
    }
};