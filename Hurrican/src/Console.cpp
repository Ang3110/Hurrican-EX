// Datei : Console.cpp

// --------------------------------------------------------------------------------------
//
// Konsolen-Klasse für Hurrican
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <optional>
#include <sstream>
#include <string>
#include <filesystem>
namespace fs = std::filesystem;
#include "Console.hpp"
#include "DX8Graphics.hpp"
#include "Gameplay.hpp"
#include "GetKeyName.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"
#include "Player.hpp"
#include "Projectiles.hpp"
#include "Tileengine.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Konsolen-Klasse
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Konstruktor
// --------------------------------------------------------------------------------------

ConsoleClass::ConsoleClass() {
    its_Alpha = 0.0f;
    Fade = 0.0f;
    Activate = true;
    Active = false;
    Showing = false;
    RenderBinary = false;

    // Text in der Konsole leeren
    for (int i = 0; i < MAX_LINES; i++)
        strcpy_s(Text[i], 1, "");

    // Text in Konsole schreiben
    for (int i = 0; i < 9; i++)
        this->print(TextArray[TEXT::CONSOLE1 + i]);

    // Lock-Puffer leeren
    Pressed.reset();

}  // Konstruktor

// --------------------------------------------------------------------------------------
// Destruktor
// --------------------------------------------------------------------------------------

ConsoleClass::~ConsoleClass() {
    // DKS - There is no need call this explicitly, it leads to a double-free:
    // ConsoleGFX.~DirectGraphicsSprite();	// Grafik freigeben
}  // Destruktor

void ConsoleClass::LoadSprites() {
    ConsoleGFX.LoadImage("console.png", 512, 256, 512, 256, 1, 1);  // Grafik laden
}

// --------------------------------------------------------------------------------------
// Konsole anzeigen
// --------------------------------------------------------------------------------------

void ConsoleClass::ShowConsole() {
    // DKS - modified code to support scaled fonts (less lines displayed) and allow joystick input
    static float cursorcount = 0.0f;
    int scale_factor = pDefaultFont->GetScaleFactor();               // DKS - added font scaling support
    int console_lines = MAX_LINES / pDefaultFont->GetScaleFactor();  // DKS - ditto
    int line_spacing = 12 * scale_factor;
    // a = int (its_Alpha * 8 / 9);  //DKS - This line was commented out in original source
    int a = static_cast<int>(its_Alpha);

    float yoffset = -255.0f + its_Alpha - 1.0f;

    D3DCOLOR Color = D3DCOLOR_RGBA(255, 255, 255, a);
    ConsoleGFX.RenderSpriteScaled(0, yoffset, 640, 256, Color);

    // DKS- Fixed for low-res devices using scaled fonts:
    //// Text anzeigen
    // for (int i=MAX_LINES-ConsoleLines, line_pos=0; i<MAX_LINES; i++, line_pos++)
    //{
    //    a = int (its_Alpha * 8 / 9);
    //    Color = D3DCOLOR_RGBA(128, 128, 255, a);
    //    pDefaultFont->DrawText(26, yoffset + static_cast<float>(10 + line_pos * line_spacing), Text[i], Color);
    //}

    // DKS-Draw array of lines of text, but only draw the lines that will fit on the screen
    //     using the current font scaling. Low-res devices like 320x240can only display
    //     8 lines instead of 16, for example:
    Color = D3DCOLOR_RGBA(128, 128, 255, a);
    for (int i = 0; i < console_lines; i++) {
        int array_off = MAX_LINES - console_lines + i;
        // DKS - Do a bounds check here just to be extra safe:
        if (array_off >= 0 && array_off < MAX_LINES)
            pDefaultFont->DrawText(26, yoffset + static_cast<float>(10 + i * line_spacing), Text[array_off], Color);
    }

    std::string Temp(">");
    Temp.append(Buffer);

    // Cursor animieren
    cursorcount += Timer.sync(0.3f);

    if (cursorcount >= 2.0f)
        cursorcount = 0.0f;

    Color = D3DCOLOR_RGBA(255, 255, 255, a);
    pDefaultFont->DrawText(26 - 6 * scale_factor, yoffset + 10 + console_lines * line_spacing, Temp.c_str(), Color);

    // Measure the prompt and the text before the insertion point in this font.
    // Use a thin caret inside a command so it never hides the next letter.
    if (cursorcount < 1.0f) {
        const bool atEnd = cursor + 1 == Temp.size();
        Temp.resize(cursor + 1);
        const int x = 26 - 6 * scale_factor + pDefaultFont->StringLength(Temp.c_str());
        RenderRect(x, yoffset + 10 + console_lines * line_spacing, (atEnd ? 9 : 2) * scale_factor,
                   line_spacing, D3DCOLOR_RGBA(255, 255, 255, atEnd ? a * 2 / 3 : a));
    }
    if (keyboardVisible)
        DrawKeyboard();
}  // ShowConsole

// --------------------------------------------------------------------------------------
// In-game cheats
// --------------------------------------------------------------------------------------

namespace {
void MaxWeapons(PlayerClass &player) {
    std::fill_n(player.CurrentWeaponLevel, 3, 8);
    player.CurrentWeaponLevel[3] = 16;
    player.BlitzLength = player.CurrentWeaponLevel[3] + 1;
}

void GiveAll(PlayerClass &player) {
    MaxWeapons(player);
    player.Energy = MAX_ENERGY;
    player.Armour = MAX_ARMOUR;
    player.GiveShield();
    player.Grenades = std::max(player.Grenades, PLAYER_MAXEXTRAS);
    player.PowerLines = std::max(player.PowerLines, PLAYER_MAXEXTRAS);
    player.SmartBombs = std::max(player.SmartBombs, 1);
    player.AutoFireExtra = std::max(player.AutoFireExtra, 500.0f);
    player.RiesenShotExtra = std::max(player.RiesenShotExtra, 500.0f);
}

struct CheatCommand {
    const char *name;
    const char *description;
    int unlock;
    bool PlayerClass::*toggle;
    void (*grant)(PlayerClass &) = nullptr;
};

// Keep the original unlock codes available without revealing them in help.
const CheatCommand cheatCommands[] = {
    {"god", "toggle invulnerability", CHEAT::GOD, &PlayerClass::GodMode},
    {"fly", "toggle flight (up/jump, down/crouch)", -1, &PlayerClass::FlyMode},
    {"noclip", "toggle flight through walls", -1, &PlayerClass::NoClip},
    {"infinite lives", "toggle free respawns", -1, &PlayerClass::InfiniteLives},
    {"infinite time", "toggle timer freeze", -1, &PlayerClass::InfiniteTime},
    {"give all", "max weapons, power-ups and diamonds", -1, nullptr, GiveAll},
    {nullptr, "Wheel mode", CHEAT::RAD, &PlayerClass::WheelMode},
    {nullptr, "Flamethrower", CHEAT::FLAMER, &PlayerClass::FlameThrower},
    {nullptr, "Extra weapons", CHEAT::EXTRAS, nullptr, [](PlayerClass &p) {
        p.PowerLines = p.Grenades = p.SmartBombs = 999;
    }},
    {nullptr, "Weapon upgrades", CHEAT::WAFFEN, nullptr, MaxWeapons},
    {nullptr, "99 lives", CHEAT::SCHILD, nullptr, [](PlayerClass &p) { p.Lives = 99; }},
    {nullptr, "999 time", CHEAT::ZEIT, nullptr, [](PlayerClass &p) { p.TimeRemaining = 999.0f; }},
    {nullptr, "Autofire", CHEAT::AUTOFIRE, nullptr, [](PlayerClass &p) { p.AutoFireExtra += 500; }},
    {nullptr, "Supershot", CHEAT::SUPERSHOT, nullptr, [](PlayerClass &p) { p.RiesenShotExtra += 500; }},
};
} // namespace

bool ConsoleClass::CheckCheat() {
    // Parse only the cheat text. Map names and other console arguments retain their case.
    std::istringstream input(Buffer);
    std::string command, word;
    int target = -1;
    while (input >> word) {
        for (char &c : word)
            c = static_cast<char>(SDL_tolower(static_cast<unsigned char>(c)));
        if (command.empty() && target < 0 && (word == "p1" || word == "p2" || word == "player1" || word == "player2")) {
            target = word.back() - '1';
            continue;
        }
        if (!command.empty())
            command += ' ';
        command += word;
    }

    if (target < 0 && (command == "help" || command == "cheats")) {
        if (command == "help") {
            print("Console commands");
            print("clear - clear console");
            print("levelinfo - show level information");
            print("maxfps x - set maximum framerate (0 = unlimited)");
            print("setspeed x - set game speed (default 10)");
            print("loadmap name - load level");
            print("minimap - save minimap to disk");
            print("quit - quit game immediately");
        }
        print("Both by default. Try p1 god or p2 fly");
        for (const auto &cheat : cheatCommands)
            if (cheat.name)
                print(std::string(cheat.name) + " - " + cheat.description);
        return true;
    }

    const auto match = [&](const CheatCommand &cheat) {
        return (cheat.name && command == cheat.name) ||
               (cheat.unlock >= 0 && command == convertText(Cheats[cheat.unlock]));
    };
    const auto cheat = std::find_if(std::begin(cheatCommands), std::end(cheatCommands), match);
    if (cheat == std::end(cheatCommands)) {
        if (target < 0 && command.rfind("player", 0) != 0 &&
            !(command.size() >= 2 && command[0] == 'p' && SDL_isdigit(command[1])))
            return false;
        print("Use p1 or p2 followed by a cheat.");
        return true;
    }
    if (SpielZustand != GameStateEnum::GAMELOOP || Player[0].GameOverTimer > 0.0f || DEMOPlaying) {
        print("Start a level to use cheats.");
        return true;
    }
    if (target >= NUMPLAYERS) {
        print("Player 2 is only available in co-op.");
        return true;
    }

    const int first = std::max(0, target);
    const int end = target < 0 ? NUMPLAYERS : first + 1;
    // A mixed pair switches on together. Repeating the command switches both off.
    const auto flag = cheat->toggle;
    bool enable = false;
    std::string feedback;
    for (int p = first; p < end; ++p) {
        if (Player[p].Handlung == PlayerActionEnum::TOT)
            continue;
        if (!feedback.empty())
            feedback += " + ";
        feedback += p == 0 ? "P1" : "P2";
        if (flag && !(Player[p].*flag))
            enable = true;
    }
    if (feedback.empty()) {
        print("That player is out of lives.");
        return true;
    }
    if (flag == &PlayerClass::NoClip && !enable) {
        for (int p = first; p < end; ++p) {
            const auto &player = Player[p];
            if (CoopPlayerReady(player) && TileEngine.OverlapsSolidWall(player.xpos, player.ypos, player.CollideRect)) {
                print(p == 0 ? "Move P1 clear of the wall first." : "Move P2 clear of the wall first.");
                return true;
            }
        }
    }

    const bool personalDiamonds = target >= 0 && NUMPLAYERS == 2;
    for (int p = first; p < end; ++p) {
        auto &player = Player[p];
        if (player.Handlung == PlayerActionEnum::TOT)
            continue;
        if (flag)
            player.*flag = enable;
        else
            cheat->grant(player);
        if (flag == &PlayerClass::FlameThrower && !enable)
            SoundManager.StopWave(SOUND::FLAMETHROWER + player.SoundOff);
        if (cheat->grant == GiveAll)
            player.FullDiamonds = personalDiamonds;
    }
    if (cheat->grant == GiveAll && !personalDiamonds)
        Player[0].CollectedDiamonds = DIAMONDS_FOR_EXTRALIFE - 1;

    SoundManager.PlayWave(100, 128, 15000, SOUND::MESSAGE);
    Player[0].Score = 0;
    HasCheated = true;
    feedback += ' ';
    feedback += cheat->name ? cheat->name : cheat->description;
    if (flag)
        feedback += enable ? " on" : " off";
    print(feedback);
    return true;
}

void ConsoleClass::CheckCommands() {
#if defined(ENABLE_CONSOLE_COMMANDS)
    if (CheckCheat())
        return;
#endif

    if (CONSOLE_COMMAND("clear")) {
        for (int i = 0; i < MAX_LINES; i++)
            strcpy_s(Text[i], "");

        strcpy_s(Buffer, "");
    } else

        // Levelinfo anzeigen
        if (CONSOLE_COMMAND("levelinfo")) {
        std::string StringBuffer;

        this->print(" ");
        this->print("Levelinfo");
        this->print("-------------");
        this->print(" ");

        this->print(TileEngine.Beschreibung);

        StringBuffer = "Level Offset X : ";
        StringBuffer += std::to_string(TileEngine.XOffset);
        this->print(StringBuffer);

        StringBuffer = "Level Offset Y : ";
        StringBuffer += std::to_string(TileEngine.XOffset);
        this->print(StringBuffer);

        StringBuffer = "Level Size X : ";
        StringBuffer += std::to_string(TileEngine.LEVELSIZE_X);
        this->print(StringBuffer);

        StringBuffer = "Level Size Y : ";
        StringBuffer += std::to_string(TileEngine.LEVELSIZE_Y);
        this->print(StringBuffer);
    } else

        // Spiel sofort verlassen
        if (CONSOLE_COMMAND("quit")) {
        this->print("Shutting down ...");
        GameRunning = false;
    }

    // max FPS setzen
    if (CONSOLE_COMMAND_ARG("maxfps ", 7)) {
        // Bis zu der Zahl vorgehen
        int argument = GetIntFromBuffer(7);

        std::string StringBuffer = "Setting maximum Framerate to ";
        StringBuffer += std::to_string(argument);
        StringBuffer += " ...";
        this->print(StringBuffer);

        // und FPS Setzen
        Timer.SetMaxFPS(argument);
    }

    //#ifndef NDEBUG
    // Speed setzen
    if (CONSOLE_COMMAND_ARG("setspeed ", 9)) {
        // Bis zu der Zahl vorgehen
        int argument = GetIntFromBuffer(9);

        std::string StringBuffer = "Setting Speed to ";
        StringBuffer += std::to_string(argument);
        StringBuffer += " ...";
        this->print(StringBuffer);

        // und Speed Setzen
        Timer.SetMoveSpeed(static_cast<float>(argument));
    }
    //#endif

    // Stage laden
    if (CONSOLE_COMMAND_ARG("loadmap ", 8)) {
        std::string mapname = std::string(Buffer).substr(8);

        // Meldung ausgeben
        std::string msg = std::string("Loading Level ") + mapname + " ...";
        this->print(msg.c_str());

        // und Level laden
        if (mapname.length() < 4 || mapname.substr(mapname.length() - 4) != ".map")
            mapname += ".map";

        std::string filename = g_storage_ext + "/data/levels/" + mapname;

        // Datei gefunden? Dann laden
        if (fs::exists(filename) && fs::is_regular_file(filename)) {
            for (int i = 0; i < NUMPLAYERS; i++)
                Player[i].InitNewLevel();

            this->print("found.");
            TileEngine.LoadLevel(mapname);
            Protokoll << mapname << std::endl;
        }

        // Ansonsten Fehlermeldung
        else {
            msg = std::string("Map ") + mapname + " not found!";
            this->print(msg.c_str());
        }
    }

    // Minimap anzeigen und Screenshot machen
    if (CONSOLE_COMMAND("minimap")) {
        DirectGraphics.ShowBackBuffer();

        // Screen schwarz färben
        RenderRect(0, 0, RENDERWIDTH, RENDERHEIGHT, 0xFF000000);

        // Mini Map anzeigen
        for (int i = 0; i < TileEngine.LEVELSIZE_X; i++)
            for (int j = 0; j < TileEngine.LEVELSIZE_Y; j++) {
                if (TileEngine.TileAt(i, j).Block & BLOCKWERT_WAND)
                    RenderRect(static_cast<float>(i), static_cast<float>(j), 1, 1, 0xFFFFFFFF);
                if (TileEngine.TileAt(i, j).Block & BLOCKWERT_DESTRUCTIBLE)
                    RenderRect(static_cast<float>(i), static_cast<float>(j), 1, 1, 0xFFFFFF00);
                if (TileEngine.TileAt(i, j).Block & BLOCKWERT_PLATTFORM)
                    RenderRect(static_cast<float>(i), static_cast<float>(j), 1, 1, 0xFF888888);
                if (TileEngine.TileAt(i, j).Block & BLOCKWERT_WASSER)
                    RenderRect(static_cast<float>(i), static_cast<float>(j), 1, 1, 0xFF0000FF);
            }

        std::string buf = "Level " + std::to_string(Stage);
        pDefaultFont->DrawText(3, 458, buf.c_str(), 0xFF00FF00);
        pDefaultFont->DrawText(3, 470, TileEngine.Beschreibung, 0xFF00FF00);

        bool success = DirectGraphics.TakeScreenshot("MiniMap.bmp");
        DirectGraphics.ShowBackBuffer();

        // Show the map for 2 seconds
        Timer.wait(2000);

        if (success) {
            this->print("Mini Map saved!");
        } else {
            this->print("Could not save Mini Map!");
        }
    }

    // Demo aufnehmen
    if (CONSOLE_COMMAND("record demo")) {
        NewDemo("Demo.dem");
        this->print("Recording demo");
        this->Activate = false;
        this->Fade = -25.0f;
        this->Active = false;
        this->Showing = false;
    }  // else

    // Demo anhalten
    if (CONSOLE_COMMAND("stop demo")) {
        EndDemo();
        this->print("Demo stopped");
    }  // else

    // Demo laden und abspielen
    if (CONSOLE_COMMAND("load demo")) {
        if (LoadDemo("Demo.dem") == false) {
            this->print("Error loading demo");
        } else {
            this->print("Playing demo");
            this->Activate = false;
            this->Fade = -25.0f;
            this->Active = false;
            this->Showing = false;
        }
    }  // else

    // 0 und 1 Render Mode anschalten
    if (CONSOLE_COMMAND("binary")) {
        if (this->RenderBinary == false) {
            this->print("Rendering Binary");
            this->RenderBinary = true;
        } else {
            this->print("Rendering Normal");
            this->RenderBinary = false;
        }
    }  // else

#ifndef NDEBUG
    // In Level warpen
    if (CONSOLE_COMMAND_ARG("goto ", 5)) {
        // Bis zu der Zahl vorgehen
        int argument = GetIntFromBuffer(5);

        // Level > 0? Dann dorthin springen
        //
        if (argument > MAX_LEVELS || argument <= 0) {
            this->print("Level does not exist");
        } else {
            this->Activate = false;
            this->Fade = -25.0f;
            this->Active = false;
            this->Showing = false;

            InitNewGame();

            for (int p = 0; p < NUMPLAYERS; p++) {
                Player[p].Aktion.reset();

                Stage = argument;
                NewStage = argument;
            }

            InitNewGameLevel();
        }
    }  // else
#endif

    if (CONSOLE_COMMAND("light cool")) {
        TileEngine.ComputeCoolLight();
    }

    if (CONSOLE_COMMAND("lamp")) {
        TileEngine.ToggleLamp();
    }

    // strcpy_s(Buffer, "Error : Unknown Command !");

}  // CheckCommands

// --------------------------------------------------------------------------------------
// Eine Zeile hochscrollen
// --------------------------------------------------------------------------------------

void ConsoleClass::ScrollUp() {
    // Zeilen eins hochscrollen
    // DKS - Fixed overwriting of the lines buffer by one line:
    /*for (int i = 0; i < MAX_LINES; i++)*/
    for (int i = 0; i < MAX_LINES - 1; i++)
        strcpy_s(Text[i], Text[i + 1]);

    // Und unterste Zeile mit der letzten eingabe füllen
    /*strcpy_s(Text[MAX_LINES], Buffer);*/
    strcpy_s(Text[MAX_LINES - 1], Buffer);
    Buffer[0] = '\0';
    cursor = 0;
}  // ScrollUp

// --------------------------------------------------------------------------------------
// Checken ob was eingegeben wurde
// --------------------------------------------------------------------------------------

// DKS - Added joystick support:
namespace {
// The same key rectangles drive rendering, D-pad navigation and pointer hits.
struct ConsoleKey {
    const char *label;
    int input;
    std::optional<MenuPadButton> shortcut = std::nullopt;
};

constexpr ConsoleKey keyboard[][10] = {
    {{"1",'1'}, {"2",'2'}, {"3",'3'}, {"4",'4'}, {"5",'5'}, {"6",'6'}, {"7",'7'}, {"8",'8'}, {"9",'9'}, {"0",'0'}},
    {{"Q",'q'}, {"W",'w'}, {"E",'e'}, {"R",'r'}, {"T",'t'}, {"Y",'y'}, {"U",'u'}, {"I",'i'}, {"O",'o'}, {"P",'p'}},
    {{"A",'a'}, {"S",'s'}, {"D",'d'}, {"F",'f'}, {"G",'g'}, {"H",'h'}, {"J",'j'}, {"K",'k'}, {"L",'l'}, {"-",'-'}},
    {{"Z",'z'}, {"X",'x'}, {"C",'c'}, {"V",'v'}, {"B",'b'}, {"N",'n'}, {"M",'m'}, {".",'.'}, {"_",'_'}, {"/",'/'}},
    {{nullptr,DIK_LEFT}, {nullptr,DIK_UP}, {nullptr,DIK_DOWN}, {nullptr,DIK_RIGHT},
     {"Space",DIK_SPACE,MenuPadButton::Space}, {"Erase",DIK_BACK,MenuPadButton::Erase},
     {"Enter",DIK_RETURN,MenuPadButton::Submit}, {"Close",DIK_ESCAPE,MenuPadButton::Back}}
};

constexpr int keyRows = std::size(keyboard);
constexpr int keyColumns = std::size(keyboard[0]);
constexpr int keyCount(int row) {
    return row == keyRows - 1 ? 8 : keyColumns;
}

SDL_Rect KeyBounds(int row, int col) {
    const int pitch = 600 / keyCount(row);
    return {22 + col * pitch, 263 + row * 41, pitch - 4, 37};
}

// The bitmap font has no Unicode arrows. Draw them at the same scale on
// every keyboard layout without relying on a locale-specific glyph.
void DrawArrowKey(const SDL_Rect &rect, int key, D3DCOLOR ink) {
    const int x = rect.x + rect.w / 2, y = rect.y + rect.h / 2;
    const bool horizontal = key == DIK_LEFT || key == DIK_RIGHT;
    const int sign = key == DIK_LEFT || key == DIK_UP ? -1 : 1;
    if (horizontal)
        RenderRect(x - (sign > 0 ? 10 : 0), y - 2, 10, 4, ink);
    else
        RenderRect(x - 2, y - (sign > 0 ? 10 : 0), 4, 10, ink);
    for (int step = 0; step < 5; ++step) {
        const int offset = sign * (step * 2 + 1) - 1;
        const int half = 9 - step * 2;
        if (horizontal)
            RenderRect(x + offset, y - half, 2, half * 2, ink);
        else
            RenderRect(x - half, y + offset, half * 2, 2, ink);
    }
}
} // namespace

void ConsoleClass::DrawKeyboard() {
    const int alpha = static_cast<int>(its_Alpha);
    const int previousScale = pDefaultFont->GetScaleFactor();
    DirectGraphics.SetColorKeyMode();
    const auto *pad = DirectInput.GetJoystick(activePad);
    pDefaultFont->SetScaleFactor(2);
    RenderRect(16, 257, 608, 213, D3DCOLOR_RGBA(5, 11, 32, alpha * 9 / 10));
    for (int row = 0; row < keyRows; ++row) {
        for (int col = 0; col < keyCount(row); ++col) {
            const auto rect = KeyBounds(row, col);
            const bool selected = selectedKey == row * keyColumns + col;
            const auto edge = selected ? D3DCOLOR_RGBA(148, 240, 255, alpha) : D3DCOLOR_RGBA(70, 97, 156, alpha);
            const auto fill = selected ? D3DCOLOR_RGBA(24, 88, 170, alpha) : D3DCOLOR_RGBA(14, 26, 63, alpha);
            const auto ink = selected ? D3DCOLOR_RGBA(255, 255, 255, alpha) : D3DCOLOR_RGBA(198, 218, 255, alpha);
            const int inset = selected ? 2 : 1;
            RenderRect(rect.x, rect.y, rect.w, rect.h, edge);
            RenderRect(rect.x + inset, rect.y + inset, rect.w - 2 * inset, rect.h - 2 * inset, fill);
            const auto &key = keyboard[row][col];
            if (!key.label) {
                DrawArrowKey(rect, key.input, ink);
                continue;
            }
            const int binding = pad && key.shortcut ? pad->MenuBinding(*key.shortcut) : -1;
            const int center = rect.x + rect.w / 2;
            const int top = binding < 0 ? rect.h / 2 - 12 : 1;
            pDefaultFont->DrawTextCenterAlign(center, rect.y + top, key.label, ink, 0);
            if (binding >= 0) {
                // Keep the shortcut inside the same clickable key as its action.
                const auto hint = binding < MAX_RAW_JOYSTICKBUTTONS ? "(" + std::to_string(binding + 1) + ")" :
                                  InputBinding::Pad(binding).Label(pad);
                pDefaultFont->SetScaleFactor(1);
                pDefaultFont->DrawTextCenterAlign(center, rect.y + 22, hint.c_str(),
                                                  D3DCOLOR_RGBA(148, 240, 255, alpha), 0);
                pDefaultFont->SetScaleFactor(2);
            }
        }
    }
    pDefaultFont->SetScaleFactor(previousScale);
}

void ConsoleClass::Recall(int step) {
    if ((step < 0 && historyIndex == 0) || (step > 0 && historyIndex == history.size()))
        return;
    if (historyIndex == history.size()) {
        draft = Buffer;
        draftCursor = cursor;
    }
    historyIndex = step < 0 ? historyIndex - 1 : historyIndex + 1;
    const bool restoreDraft = historyIndex == history.size();
    const auto &line = restoreDraft ? draft : history[historyIndex];
    strcpy_s(Buffer, line.c_str());
    cursor = restoreDraft ? draftCursor : line.size();
}

void ConsoleClass::EnterKey(int key) {
    const size_t length = strlen(Buffer);
    switch (key) {
        case DIK_ESCAPE:
            Hide();
            break;
        case DIK_UP:
        case DIK_DOWN:
            Recall(key == DIK_UP ? -1 : 1);
            break;
        case DIK_LEFT:
            if (cursor > 0)
                --cursor;
            break;
        case DIK_RIGHT:
            if (cursor < length)
                ++cursor;
            break;
        case DIK_HOME:
            cursor = 0;
            break;
        case DIK_END:
            cursor = length;
            break;
        case DIK_RETURN:
            if (Buffer[0]) {
                // Commands can print (and clear the input), so save the typed line first.
                if (history.empty() || history.back() != Buffer) {
                    if (history.size() == 32)
                        history.pop_front();
                    history.emplace_back(Buffer);
                }
                historyIndex = history.size();
                draft.clear();
                CheckCommands();
                if (Buffer[0])
                    ScrollUp();
                cursor = 0;
            }
            break;
        case DIK_BACK:
            if (cursor == 0)
                break;
            --cursor;
            [[fallthrough]];
        case DIK_DELETE:
            if (cursor < length)
                memmove(Buffer + cursor, Buffer + cursor + 1, length - cursor);
            break;
        default: {
            if (key < ' ' || key > '~' || length >= MAX_CHARS - 1 || pDefaultFont->StringLength(Buffer) >= 570)
                return;
            memmove(Buffer + cursor + 1, Buffer + cursor, length - cursor + 1);
            Buffer[cursor++] = static_cast<char>(key);
            break;
        }
    }
}

void ConsoleClass::HandleEvent(const SDL_Event &event) {
    if (!Active)
        return;

    glm::vec2 point;
    bool press = false;
#if SDL_VERSION_ATLEAST(2, 0, 0)
    if (event.type == SDL_FINGERDOWN) {
        if (event.tfinger.touchId == SDL_MOUSE_TOUCHID)
            return;
        point = DirectGraphics.TouchToInterface({event.tfinger.x, event.tfinger.y});
        mouseActive = false;
        press = true;
    } else if ((event.type == SDL_MOUSEMOTION && event.motion.which == SDL_TOUCH_MOUSEID) ||
               (event.type == SDL_MOUSEBUTTONDOWN && event.button.which == SDL_TOUCH_MOUSEID)) {
        return;
    } else
#endif
    if (event.type == SDL_MOUSEMOTION) {
        if (!event.motion.xrel && !event.motion.yrel)
            return;
        point = DirectGraphics.WindowToInterface({event.motion.x, event.motion.y});
        mouseActive = true;
    } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        point = DirectGraphics.WindowToInterface({event.button.x, event.button.y});
        mouseActive = true;
        press = true;
    } else {
        return;
    }
    // Reveal on real pointer input even when the pointer is between keys.
    keyboardVisible = true;
    activePad = -1;
    for (int row = 0; row < keyRows; ++row) {
        for (int col = 0; col < keyCount(row); ++col) {
            const auto rect = KeyBounds(row, col);
            if (point.x < rect.x || point.x >= rect.x + rect.w || point.y < rect.y || point.y >= rect.y + rect.h)
                continue;
            selectedKey = row * keyColumns + col;
            if (press)
                EnterKey(keyboard[row][col].input);
            return;
        }
    }
}

void ConsoleClass::MoveSelection(int direction) {
    int row = selectedKey / keyColumns;
    int col = selectedKey % keyColumns;
    if (direction == DIK_UP || direction == DIK_DOWN) {
        const auto rect = KeyBounds(row, col);
        row = (row + keyRows + (direction == DIK_DOWN ? 1 : -1)) % keyRows;
        col = (rect.x + rect.w / 2 - 20) * keyCount(row) / 600;
    } else {
        col = (col + keyCount(row) + (direction == DIK_RIGHT ? 1 : -1)) % keyCount(row);
    }
    selectedKey = row * keyColumns + col;
}

bool ConsoleClass::RepeatKey::Pressed(int key, Uint32 now) {
    const bool changed = key != held;
    held = key;
    if (!key || (!changed && !SDL_TICKS_PASSED(now, repeatAt)))
        return false;
    repeatAt = now + (changed ? 330 : 100);
    return true;
}

void ConsoleClass::CheckController() {
    const Uint32 now = SDL_GetTicks();
    for (int slot = 0; slot < MAX_JOYSTICKS && Active; ++slot) {
        auto &input = padInputs[slot];
        const auto *pad = DirectInput.GetJoystick(slot);
        if (!pad) {
            input = {};
            continue;
        }

        // The D-pad and left stick select keys. The right stick edits the
        // command without moving that selection. Use each pad's own deadzone.
        int move = 0, arrow = 0;
        constexpr std::pair<PadDirection, int> directions[] = {
            {PadDirection::Left, DIK_LEFT}, {PadDirection::Right, DIK_RIGHT},
            {PadDirection::Up, DIK_UP}, {PadDirection::Down, DIK_DOWN}
        };
        for (const auto &[direction, key] : directions) {
            if (!move && pad->AutomaticDirectionPressed(direction))
                move = key;
            if (!arrow && pad->DirectionPressed(PadDirectionBinding(PadDirectionSource::RightStick, direction)))
                arrow = key;
        }
        const bool confirm = pad->ButtonEnterPressed();
        const bool cancel = pad->MenuButtonPressed(MenuPadButton::Back);
        const bool space = pad->MenuButtonPressed(MenuPadButton::Space);
        const bool submit = pad->MenuButtonPressed(MenuPadButton::Submit);
        const bool navigate = input.navigation.Pressed(move, now);
        const bool edit = input.arrow.Pressed(arrow, now);
        const bool erase = input.erase.Pressed(pad->MenuButtonPressed(MenuPadButton::Erase) ? DIK_BACK : 0, now);
        if (navigate || edit || erase || (confirm && !input.confirmHeld) ||
            (space && !input.spaceHeld) || (submit && !input.submitHeld)) {
            keyboardVisible = true;
            activePad = slot;
            mouseActive = false;
        }
        if (navigate)
            MoveSelection(move);
        // Only the face button cancels. Select belongs to the console chord.
        if (cancel && !input.cancelHeld)
            Hide();
        else if (submit && !input.submitHeld)
            EnterKey(DIK_RETURN);
        else if (erase)
            EnterKey(DIK_BACK);
        else if (space && !input.spaceHeld)
            EnterKey(DIK_SPACE);
        else if (confirm && !input.confirmHeld)
            EnterKey(keyboard[selectedKey / keyColumns][selectedKey % keyColumns].input);
        else if (edit)
            EnterKey(arrow);
        input.confirmHeld = confirm;
        input.cancelHeld = cancel;
        input.spaceHeld = space;
        input.submitHeld = submit;
    }
}

void ConsoleClass::CheckInput() {
    CheckController();
    const int count = std::min(DirectInput.NumberOfKeys, static_cast<int>(Pressed.size()));
    for (int scan = 0; scan < count && Active; ++scan) {
        const bool down = TastaturPuffer[scan] != 0;
        const bool pressed = down && !Pressed[scan];
        Pressed[scan] = down;
        if (!pressed || scan == ConsoleKeyIndex)
            continue;

        int key = KeyCode(scan);
        if (key == DIK_NUMPADENTER)
            key = DIK_RETURN;
        if (key != DIK_UP && key != DIK_DOWN && key != DIK_LEFT && key != DIK_RIGHT &&
            key != DIK_HOME && key != DIK_END && key != DIK_DELETE && key != DIK_RETURN &&
            key != DIK_BACK && key != DIK_ESCAPE && key != DIK_SPACE) {
            const char *name = GetKeyName(key);
            if (strlen(name) != 1)
                continue;
            key = (KeyDown(DIK_LSHIFT) || KeyDown(DIK_RSHIFT)) ? *name : SDL_tolower(static_cast<unsigned char>(*name));
        }
        keyboardVisible = false;
        activePad = -1;
        mouseActive = false;
        SoundManager.PlayWave(100, 128, 15000, SOUND::CLICK);
        EnterKey(key);
    }
}

void ConsoleClass::Open() {
    Fade = 25.0f;
    Active = Showing = true;
    Buffer[0] = '\0';
    draft.clear();
    historyIndex = history.size();
    keyboardVisible = false;
    mouseActive = false;
    cursor = draftCursor = 0;
    padInputs = {};
    activePad = -1;
    const int count = std::min(DirectInput.NumberOfKeys, static_cast<int>(Pressed.size()));
    for (int scan = 0; scan < count; ++scan)
        Pressed[scan] = TastaturPuffer[scan] != 0;
}

void ConsoleClass::Hide() {
    Fade = -25.0f;
    Active = false;
    keyboardVisible = false;
    mouseActive = false;
}

void ConsoleClass::PollToggle() {
    bool toggle = TastaturPuffer[ConsoleKeyIndex] != 0;
#if defined(GCW)
    toggle |= KeyDown(DIK_HOME);
#endif
    bool requested = toggle && Activate;
    Activate = !toggle;
    pauseRequested = false;
    int opener = -1;
    constexpr Uint32 openHoldMs = 250;
    const Uint32 now = SDL_GetTicks();
    for (int slot = 0; slot < MAX_JOYSTICKS; ++slot) {
        auto &state = startPress[slot];
        const auto *pad = DirectInput.GetJoystick(slot);
        if (!pad) {
            state = {};
            continue;
        }
        const bool start = pad->ButtonStartPressed();
        const bool select = pad->MenuButtonPressed(MenuPadButton::View);
        if (!start && !select) {
            if (state.phase == StartPress::PauseOnRelease && !Showing && SpielZustand == GameStateEnum::GAMELOOP)
                pauseRequested = true;
            state = {};
            continue;
        }
        if (state.phase == StartPress::Consumed)
            continue;
        if (start && select) {
            // Count only the overlap on this pad, in either button order.
            if (state.phase != StartPress::Holding) {
                state.phase = StartPress::Holding;
                state.since = now;
            }
            if (Active || now - state.since >= openHoldMs) {
                requested = true;
                opener = slot;
                state.phase = StartPress::Consumed;
            }
        } else if (state.phase == StartPress::Holding) {
            // A short chord must not turn into a pause or a summary flash.
            state.phase = StartPress::Consumed;
        } else if (start && !Showing && SpielZustand == GameStateEnum::GAMELOOP) {
            state.phase = StartPress::PauseOnRelease;
        }
    }
    if (requested) {
        pauseRequested = false;
        // Don't let a second pad's pending chord reverse this toggle.
        for (auto &state : startPress)
            if (state.phase != StartPress::Idle)
                state.phase = StartPress::Consumed;
        if (Active)
            Hide();
        else {
            Open();
            activePad = opener;
            keyboardVisible = opener >= 0;
        }
    }
}

bool ConsoleClass::DoConsole() {
    if (Fade != 0.0f)
        its_Alpha += Timer.sync(2.0f * Fade);

    // Überlauf verhindern
    if (its_Alpha > 255.0f) {
        its_Alpha = 255.0f;
        Fade = 0.0f;
    }

    // Konsole ist ausgefadet ?
    if (its_Alpha < 0.0f) {
        its_Alpha = 0.0f;
        Fade = 0.0f;
    }

    // Konsole ausgefadet? Dann aussteigen
    if (!Active && its_Alpha <= 0.0f) {
        Showing = false;
        return false;
    }

    // Ansonsten Eingabe checken
    if (Active)
        CheckInput();

    // Einheitsmatrix setzen, da Konsole nicht rotiert wird
    //
    glm::mat4x4 matView;
    matView = glm::mat4x4(1.0f);
    g_matView = matView;

    // Und anzeigen
    ShowConsole();

    return true;
}  // DoCOnsole

void ConsoleClass::print(const std::string &output) {
    strcpy_s(Buffer, MAX_CHARS-1, output.c_str());
    ScrollUp();
}

void ConsoleClass::print(const char *output) {
    strcpy_s(Buffer, MAX_CHARS-1, output);
    ScrollUp();
}

int ConsoleClass::GetIntFromBuffer(int index) {
    int number = 0;

    while (Buffer[index] != '\0') {
        if (Buffer[index] >= 48 && Buffer[index] <= 58) {
            number *= 10;
            number += Buffer[index] - 48;
        }
        index++;
    }

    return number;
}

inline bool ConsoleClass::CONSOLE_COMMAND(const char* command) {
#if defined(ENABLE_CONSOLE_COMMANDS)
    return strcmp(Buffer, command) == 0;
#else
    return false;
#endif
}

inline bool ConsoleClass::CONSOLE_COMMAND_ARG(const char* command, int len) {
#if defined(ENABLE_CONSOLE_COMMANDS)
    return strncmp(Buffer, command, len) == 0;
#else
    return false;
#endif
}
