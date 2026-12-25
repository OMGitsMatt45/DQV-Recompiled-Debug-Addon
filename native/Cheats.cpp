#include "Cheats.hpp"
#include "Settings.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#include <algorithm>
#include <cstdio>

namespace pc {
namespace {
bool adventureLoaded()
{
    const int part = gGlobalSystem.getCurrentPart();
    const auto chapter = status::g_Story.chapter_;
    return (part == TOWN_PART || part == FIELD_PART) &&
           chapter >= dq5::CHAPTER_YOUNENKI && chapter <= dq5::CHAPTER_SOUNENKI &&
           status::g_Party.partyStatusData_.getOutsideCount() > 0;
}

bool validItemId(int itemId)
{
    return itemId >= 1 && itemId <= 263 &&
           static_cast<unsigned>(itemId) < dq5::level::ItemData::binary_.record_;
}

int addItem(int itemId, int quantity)
{
    if (quantity < 1 || quantity > 99 || !validItemId(itemId) ||
        status::UseItem::getItemType(itemId) == ITEM_DEBUG) {
        return cheatInvalidItem;
    }

    auto& sack = status::g_Party.haveItemSack_;
    int emptySlot = -1;
    for (int i = 0; i < sack.getMaxCount(); ++i) {
        auto& entry = sack.getItemData(i);
        if (entry.index_ == itemId) {
            const int added = std::min(quantity, 99 - static_cast<int>(entry.count_));
            if (added <= 0) {
                return cheatStackFull;
            }
            entry.count_ += static_cast<unsigned char>(added);
            return added;
        }
        if (entry.index_ == 0 && emptySlot < 0) {
            emptySlot = i;
        }
    }
    if (emptySlot < 0) {
        return cheatBagFull;
    }

    auto& entry = sack.getItemData(emptySlot);
    entry.clear();
    entry.index_ = static_cast<unsigned short>(itemId);
    entry.count_ = static_cast<unsigned char>(quantity);
    return quantity;
}

void recoverParty()
{
    auto& party = status::g_Party;
    const auto previousMode = party.getAccessMode();
    party.setBattleModeAndCarriage();
    for (int i = 0; i < party.getCount(); ++i) {
        party.getPlayerStatus(i).haveStatusInfo_.recovery();
    }
    party.setAccessMode(previousMode);
}
}

int runCheatAction(CheatAction action, int itemId, int quantity)
{
    if (action == cheatReset) {
        gameSettings().cheats = {};
        return cheatDone;
    }
    if (!adventureLoaded()) {
        return cheatAdventureRequired;
    }

    auto& party = status::g_Party;
    switch (action) {
    case cheatMaxGold:
        party.setGold(999999);
        break;
    case cheatMaxBank:
        party.setBankMoney(99999000);
        break;
    case cheatMaxCasino:
        party.setCasinoCoin(9999999);
        break;
    case cheatMaxMedals:
        party.setMedalCoin(999);
        break;
    case cheatRecoverParty:
        recoverParty();
        break;
    case cheatAddItem:
        return addItem(itemId, quantity);
    default:
        return cheatInvalidItem;
    }
    return cheatDone;
}

void cheatItemName(char* text, int size, int itemId)
{
    if (!text || size <= 0) {
        return;
    }
    if (validItemId(itemId)) {
        const auto oldStat = TextAPI::getMacroStat();
        char name[512]{};
        const int found = TextAPI::extractText(name, sizeof(name), 0x40000000, itemId);
        TextAPI::setMacroStat(oldStat);
        if (found && name[0]) {
            std::snprintf(text, size, "%s", name);
            return;
        }
    }
    std::snprintf(text, size, "Item %d", itemId);
}
}
