#ifdef DQV_NATIVE
#include "ov019/materielmenu/SettingsPanel.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/BgText.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuTemplate.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/pad.h"
#include "Settings.hpp"
#include <algorithm>
#include <stdio.h>
#include <string.h>

namespace {
// Texts in the game's font: the menu API takes pointers to strings in the
// program's memory.
char s_label[16][64];
char s_value[16][160];
constexpr int lastItemId = 263;
MenuParts s_left[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0xd0, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
MenuParts s_right[] = {
    { 0x0d, 0x0a, (short)0xf000, 0, 0, 0, 0xd0, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
void text(MenuParts* parts, char* line, int x, int y)
{
    int param = (int)line;
    parts[0].x_ = x;
    parts[0].y_ = y;
    drawMenuParts(parts, &param, 0, 0, 1);
}
void copy(char* destination, int size, const char* source)
{
    strncpy(destination, source, size - 1);
    destination[size - 1] = 0;
}
}

void SettingsPanel::open(bool inGame)
{
    inGame_ = inGame;
    page_ = pc::pageGame;
    cheatResultRow_ = -1;
    buildRows();
}

void SettingsPanel::buildRows()
{
    rowCount_ = 0;
    switch (page_) {
        case pc::pageGame:
            rows_[rowCount_++] = pc::settingTextSpeed;
            rows_[rowCount_++] = pc::settingBattleBoost;
            if (inGame_) {
                rows_[rowCount_++] = ROW_BATTLE_SPEED;
                rows_[rowCount_++] = ROW_MUSIC;
                rows_[rowCount_++] = ROW_SOUNDS;
            }
            rows_[rowCount_++] = pc::settingVolume;
            rows_[rowCount_++] = pc::settingMobileSound;
            rows_[rowCount_++] = pc::settingLanguage;
            rows_[rowCount_++] = pc::settingFps;
            break;
        case pc::pageDisplay:
            rows_[rowCount_++] = pc::settingFullscreen;
            rows_[rowCount_++] = pc::settingWindowSize;
            rows_[rowCount_++] = pc::settingFrameRate;
            rows_[rowCount_++] = pc::settingCameraZoom;
            rows_[rowCount_++] = pc::settingPicture;
            rows_[rowCount_++] = pc::settingBattleView;
            rows_[rowCount_++] = pc::settingBattleZoom;
            rows_[rowCount_++] = pc::settingStretch;
            rows_[rowCount_++] = pc::settingVsync;
            rows_[rowCount_++] = pc::settingQuality;
            rows_[rowCount_++] = pc::settingTextures;
            rows_[rowCount_++] = pc::settingSprites;
            break;
        case pc::pageCheats:
            rows_[rowCount_++] = pc::settingCheatInvincible;
            rows_[rowCount_++] = pc::settingCheatNoEncounters;
            rows_[rowCount_++] = pc::settingCheatExp;
            rows_[rowCount_++] = pc::settingCheatGold;
            if (inGame_) {
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatMaxGold;
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatMaxBank;
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatMaxCasino;
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatMaxMedals;
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatRecoverParty;
                rows_[rowCount_++] = ROW_CHEAT_ITEM;
                rows_[rowCount_++] = ROW_CHEAT_QUANTITY;
                rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatAddItem;
            }
            rows_[rowCount_++] = ROW_CHEAT_ACTION + pc::cheatReset;
            break;
        default:
            // The DS buttons (DQ V has no party chat control).
            for (int i = 0; i < pc::buttonControlCount; i++) {
                rows_[rowCount_++] = i;
            }
            rows_[rowCount_++] = ROW_RESET;
            break;
    }
    rows_[rowCount_++] = ROW_BACK;
}

int SettingsPanel::step() const
{
    return rowCount_ <= 8 ? 16 : rowCount_ <= 12 ? 11 : 10;
}

void SettingsPanel::execute(menu::MenuItem& item)
{
    menu::MenuTemplate_materiel::MATERIEL_SETTINGS(&item, rowCount_, step());
}

void SettingsPanel::change(int row, int step)
{
    if (page_ == pc::pageCheats) {
        cheatResultRow_ = -1;
        if (row == ROW_CHEAT_ITEM) {
            cheatItem_ = (cheatItem_ - 1 + lastItemId + step) % lastItemId + 1;
        } else if (row == ROW_CHEAT_QUANTITY) {
            cheatQuantity_ = std::clamp(cheatQuantity_ + step, 1, 99);
        } else if (row < pc::settingCount && pc::changeSetting(row, step)) {
            pc::saveSettings();
        }
        return;
    }
    switch (row) {
        case ROW_BATTLE_SPEED: {
            // Right: faster messages.
            int speed = g_Option.getBattleSpeed() - step;
            g_Option.setBattleSpeed(speed < 0 ? 0 : speed > 4 ? 4 : speed);
            return;
        }
        case ROW_MUSIC:
        case ROW_SOUNDS: {
            int volume = (row == ROW_MUSIC ? g_Option.getBgmVolume() : g_Option.getSeVolume()) + step;
            volume = volume < 0 ? 0 : volume > 4 ? 4 : volume;
            if (row == ROW_MUSIC) {
                g_Option.setBgmVolume(volume);
            } else {
                g_Option.setSeVolume(volume);
            }
            return;
        }
    }
    if (row < pc::settingCount && pc::changeSetting(row, step)) {
        if (row == pc::settingLanguage) {
            // The game's texts follow at once.
            status::g_Game.setLanguage((Language)pc::gameSettings().language);
            TextAPI::setLanguage(pc::gameSettings().language);
        }
        pc::requestSettingsApply();
    }
}

bool SettingsPanel::update(menu::MenuItem& item, int& redraw)
{
    if (pc::rebindWaiting()) {
        // The window binds the next key or button.
        redraw = 1;
        return false;
    }
    const int before = item.active_;
    item.execInput();
    if (item.active_ != before) {
        redraw = 1; // the chosen line shows its value between arrows
    }
    // L and R turn the pages.
    int page = page_;
    if (dss::g_Pad.edge() & PAD_BUTTON_R) {
        page = (page + 1) % pc::pageCount;
    }
    if (dss::g_Pad.edge() & PAD_BUTTON_L) {
        page = (page + pc::pageCount - 1) % pc::pageCount;
    }
    if (page != page_) {
        page_ = page;
        buildRows();
        cheatResultRow_ = -1;
        item.active_ = 0;
        item.result_ = 0;
        item.lastresult_ = 0;
        redraw = 1;
        return false;
    }
    bool activate = false;
    bool leave = false;
    switch (item.result_) {
        case menu::MenuItem::MENUITEM_RESULT_OK:
            item.result_ = 0;
            item.lastresult_ = 0;
            activate = true;
            break;
        case menu::MenuItem::MENUITEM_RESULT_CANCEL:
            item.result_ = 0;
            item.lastresult_ = 0;
            leave = true;
            break;
        case menu::MenuItem::MENUITEM_RESULT_UP:
            item.active_ = rowCount_ - 1;
            redraw = 1;
            break;
        case menu::MenuItem::MENUITEM_RESULT_DOWN:
            item.active_ = 0;
            redraw = 1;
            break;
    }
    const int row = rows_[std::clamp(item.active_, 0, rowCount_ - 1)];
    const int directions = row == ROW_CHEAT_ITEM || row == ROW_CHEAT_QUANTITY
                               ? dss::g_Pad.repeat()
                               : dss::g_Pad.edge();
    int step = 0;
    if (directions & PAD_KEY_LEFT) {
        step = -1;
    }
    if (directions & PAD_KEY_RIGHT) {
        step = 1;
    }
    if (activate) {
        if (row == ROW_BACK) {
            leave = true;
        } else if (row == ROW_RESET) {
            pc::resetControls(page_);
            pc::saveSettings();
        } else if (page_ == pc::pageKeyboard || page_ == pc::pageGamepad) {
            pc::startRebind(page_, row);
        } else if (row >= ROW_CHEAT_ACTION) {
            if (dss::g_Pad.edge() & PAD_BUTTON_A) {
                auto action = static_cast<pc::CheatAction>(row - ROW_CHEAT_ACTION);
                cheatResult_ = pc::runCheatAction(action, cheatItem_, cheatQuantity_);
                cheatResultRow_ = row;
                if (action == pc::cheatReset) {
                    pc::saveSettings();
                }
            }
        } else {
            step = 1;
        }
        redraw = 1;
    }
    const bool adjustable =
        ((page_ == pc::pageGame || page_ == pc::pageDisplay) && row != ROW_BACK) ||
        (page_ == pc::pageCheats &&
         (row < pc::settingCount || row == ROW_CHEAT_ITEM || row == ROW_CHEAT_QUANTITY));
    if (!leave && step != 0 && adjustable) {
        change(row, step);
        redraw = 1;
    }
    if (leave) {
        pc::saveSettings();
        page_ = pc::pageGame;
        buildRows();
        return true;
    }
    return false;
}

void SettingsPanel::draw(menu::MenuItem& item, int x, int w, void (*frame)(int, int, int, int, int))
{
    const int language = pc::gameSettings().language;
    const char* pages[pc::pageCount];
    for (int page = 0; page < pc::pageCount; page++) {
        pages[page] = pc::pageTitle(page, language);
    }
    drawTabs(pages, pc::pageCount, page_, x, w, frame);
    frame(x, 0x18, w, 0xc0 - 0x18, -1);
    for (int i = 0; i < rowCount_; i++) {
        const int row = rows_[i];
        const int y = 32 + i * step();
        const char* label = "";
        char value[144] = "";
        if (row == ROW_BACK) {
            label = pc::settingsBack(language);
        } else if (row == ROW_RESET) {
            label = pc::resetLabel(language);
        } else if (row == ROW_BATTLE_SPEED) {
            label = pc::battleSpeedLabel(language);
            copy(value, sizeof(value), pc::battleSpeedValue(g_Option.getBattleSpeed(), language));
        } else if (row == ROW_MUSIC || row == ROW_SOUNDS) {
            label = row == ROW_MUSIC ? pc::musicLabel(language) : pc::soundsLabel(language);
            snprintf(value, sizeof(value), "%d%%",
                     ((row == ROW_MUSIC ? g_Option.getBgmVolume() : g_Option.getSeVolume()) + 1) * 20);
        } else if (row == ROW_CHEAT_ITEM) {
            label = pc::cheatItemLabel(language);
            char itemName[120] = {};
            pc::cheatItemName(itemName, sizeof(itemName), cheatItem_);
            snprintf(value, sizeof(value), "#%d %s", cheatItem_,
                     itemName[0] ? itemName : pc::cheatResultText(pc::cheatInvalidItem, language).c_str());
        } else if (row == ROW_CHEAT_QUANTITY) {
            label = pc::cheatQuantityLabel(language);
            snprintf(value, sizeof(value), "%d", cheatQuantity_);
        } else if (row >= ROW_CHEAT_ACTION) {
            label = pc::cheatActionLabel(static_cast<pc::CheatAction>(row - ROW_CHEAT_ACTION), language);
            if (row == cheatResultRow_) {
                copy(value, sizeof(value), pc::cheatResultText(cheatResult_, language).c_str());
            } else if (i == item.active_) {
                copy(value, sizeof(value), "A");
            }
        } else if (page_ == pc::pageKeyboard || page_ == pc::pageGamepad) {
            label = pc::controlName(row, language);
            const bool waiting = pc::rebindWaiting() && pc::rebindAction() == row;
            copy(value, sizeof(value), waiting ? pc::rebindPrompt(language) : pc::bindingName(page_, row, language).c_str());
        } else {
            label = pc::settingLabel(row, language);
            copy(value, sizeof(value), pc::settingValue(row, language).c_str());
        }
        copy(s_label[i], sizeof(s_label[i]), label);
        text(s_left, s_label[i], 0x18, y);
        if (value[0]) {
            // The chosen line's value can be changed with left and right.
            const bool adjustable = i == item.active_ &&
                (page_ == pc::pageGame || page_ == pc::pageDisplay
                 || (page_ == pc::pageCheats && row < ROW_CHEAT_ACTION));
            snprintf(s_value[i], sizeof(s_value[i]), adjustable ? "< %s >" : "%s", value);
            text(s_right, s_value[i], 0x18, y);
        }
    }
    item.drawActive();
}

void drawTabs(const char* const* names, int count, int active, int x, int w,
                         void (*frame)(int, int, int, int, int))
{
    // L, a small window per tab as wide as its name, R; the chosen tab's name
    // in yellow. Texts are drawn in 8-pixel cells: tabs on that grid. When
    // they are too many, the ones around the chosen tab.
    MenuParts parts[] = {
        { 0x0d, 0x09, (short)0xf000, 0, 0, 5, 0x10, 0xe },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    enum { MAX_TABS = 8 };
    int widths[MAX_TABS];
    count = count < MAX_TABS ? count : MAX_TABS;
    for (int k = 0; k < count; k++) {
        setBgTextFontSize(10);
        drawBgTextWrapped(NULL, 0, 0, 0, names[k], 0);
        widths[k] = (getBgTextWidth() + 16 + 7) & ~7;
    }
    const int room = (w - 0x20) & ~7;
    int first = active, last = active + 1, total = count > 0 ? widths[active] : 0;
    for (bool grew = true; grew;) {
        grew = false;
        if (last < count && total + widths[last] <= room) {
            total += widths[last++];
            grew = true;
        }
        if (first > 0 && total + widths[first - 1] <= room) {
            total += widths[--first];
            grew = true;
        }
    }
    int tabX = (x + (w - total) / 2) & ~7;
    if (tabX < x + 0x10) {
        tabX = x + 0x10;
    }
    for (int k = first; k < last; k++) {
        int param = (int)names[k];
        parts[0].w_ = widths[k];
        drawMenuParts(parts, &param, tabX, 0, k == active ? g_menuPartsColor[1] : g_menuPartsColor[0]);
        // Japanese glyphs are taller than the frame's inside: names alone.
        if (status::g_Game.language_ != Japanese) {
            frame(tabX, 0, widths[k], 0x18, -1);
        }
        tabX += widths[k];
    }
    if (count > 1) {
        int param = (int)"L";
        parts[0].w_ = 0x10;
        drawMenuParts(parts, &param, x, 0, g_menuPartsColor[0]);
        param = (int)"R";
        drawMenuParts(parts, &param, x + w - 0x10, 0, g_menuPartsColor[0]);
    }
}
#endif
