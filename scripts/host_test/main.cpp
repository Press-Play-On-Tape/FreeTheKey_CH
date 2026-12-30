// Plays Free The Key on this computer: see run.sh. The sketch itself is included,
// so its own setup() and loop() run, a tick at a time.
#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include "FreeTheKey_CH.ino"
#include "original_rules.h"

// --- the board: what CHGfx.cpp, Debug.cpp and the chip do ---------------------------

static uint32_t now = 0;
static uint8_t held = 0;
uint32_t micros() { return now; }
uint8_t chgame_readButtons() { return held; }
bool framebufferKept();                             // framebuffer.cpp
void framebufferGuard();
static uint8_t scratch[1024];
uint8_t *gfx_chunkScratch() { return scratch; }
void gfx__begin(uint8_t, uint8_t) {}
void gfx__begin12(uint8_t) {}
void gfx_wait() {}
void gfx_waitRow(int) {}
int gfx_flushRow() { return GFX_H; }
bool gfx__paletteTake(uint16_t out[16]);
static uint16_t shown[16];
static uint8_t glass[GFX_FB_BYTES];
void gfx_flushAsync() { gfx__paletteTake(shown); memcpy(glass, gfx_fb, sizeof glass); }
namespace dbg { void begin(const char *) {} void poll() {} }

static void fail(const std::string &what) { fprintf(stderr, "FAILED at tick %u: %s\n", chgame.frameCount, what.c_str()); exit(1); }
#define expect(ok, what) do { if (!(ok)) fail(what); } while (0)

static void shot(const std::string &name) {
    FILE *f = fopen(("shots/" + name + ".ppm").c_str(), "wb");
    fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        const uint8_t two = glass[y * GFX_FB_STRIDE + x / 2];
        const uint16_t c = shown[(x & 1) ? two >> 4 : two & 15];
        const uint8_t rgb[3] = { (uint8_t)((c >> 12) * 17), (uint8_t)((c >> 7 & 15) * 17), (uint8_t)((c >> 1 & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

static void tick(uint8_t buttons = 0) {
    held = buttons;
    now += 25000;
    loop();
    expect(framebufferKept(), "drew past the end of the framebuffer");
}
static void press(uint8_t b) { tick(b); tick(0); }
static void ticks(int n, uint8_t b = 0) { while (n--) tick(b); }
static void toState(GameState want, const char *what) { for (int i = 0; game.state != want; i++) { expect(i < 60, std::string("never got to ") + what); tick(); } ticks(14); }

static const uint8_t Buttons[4] = { LEFT_BUTTON, RIGHT_BUTTON, UP_BUTTON, DOWN_BUTTON };
static Dir dirOf(int i) { return static_cast<Dir>(i); }

// --- playing ------------------------------------------------------------------------

struct Step { uint8_t block; Dir dir; };

// The fewest moves, found afresh with the game's own Board.
static std::vector<Step> answer(int level) {

    static Board b; b.load(level);
    const auto pack = [](const Board &b) { uint64_t k = 0; for (int i = 0; i < b.count; i++) k = k * 8 + (b.blocks[i].upright() ? b.blocks[i].y : b.blocks[i].x); return k; };
    const auto unpack = [](Board &b, uint64_t k) { for (int i = b.count; i--; k /= 8) (b.blocks[i].upright() ? b.blocks[i].y : b.blocks[i].x) = k % 8; };
    struct From { uint64_t key; Step step; };
    std::unordered_map<uint64_t, From> from; std::queue<uint64_t> queue;
    const uint64_t start = pack(b); from[start] = { start, {} }; queue.push(start);

    while (!queue.empty()) {
        uint64_t at = queue.front(); queue.pop();
        unpack(b, at);
        if (b.freed()) {
            std::vector<Step> steps;
            for (; at != start; at = from[at].key) steps.insert(steps.begin(), from[at].step);
            return steps;
        }
        for (uint8_t i = 0; i < b.count; i++) for (int d = 0; d < 4; d++) {
            unpack(b, at); b.undos = 0; b.x = b.blocks[i].x; b.y = b.blocks[i].y;
            if (b.slide(dirOf(d)) && from.emplace(pack(b), From{ at, { i, dirOf(d) } }).second) queue.push(pack(b));
        }
    }
    fail("level " + std::to_string(level + 1) + " can't be solved");
    return {};

}

// Moves the cursor on to a block with the buttons, by the shortest way.
static void goTo(uint8_t block) {

    static Board b;
    while (game.board.selected() != block) {
        b = game.board;
        int from[36], by[36]; for (int &f : from) f = -1;
        std::queue<int> queue; const int start = b.y * 6 + b.x; from[start] = start; queue.push(start);
        int end = -1;
        while (!queue.empty() && end < 0) {
            const int at = queue.front(); queue.pop();
            for (int d = 0; d < 4; d++) {
                b.x = at % 6; b.y = at / 6; b.moveCursor(dirOf(d));
                const int to = b.y * 6 + b.x; expect(b.x < 6 && b.y < 6, "the cursor stays on the grid");
                if (from[to] >= 0) continue;
                from[to] = at; by[to] = d; queue.push(to);
                if (b.selected() == block) { end = to; break; }
            }
        }
        expect(end >= 0, "every block can be reached");
        while (from[end] != start) end = from[end];
        press(Buttons[by[end]]);
    }

}

static void solve(int level, const std::string &name) {

    const std::vector<Step> steps = answer(level);
    expect(steps.size() == Board::target(level), "the target is the fewest");
    for (size_t i = 0; i < steps.size(); i++) {
        expect(game.state == GameState::Play, "won too soon");
        goTo(steps[i].block);
        tick(A_BUTTON); tick(A_BUTTON | Buttons[(int)steps[i].dir]);
        expect(game.board.moves == i + 1, "one move");
        if (!name.empty() && i == steps.size() / 2) shot(name + "_Sliding");
        tick(0);
    }
    expect(game.state == GameState::Won, "solved");

}

static void toTitle() { ticks(30); press(A_BUTTON); toState(GameState::Title, "the title"); ticks(40); }
static void toLevels() { toTitle(); press(A_BUTTON); toState(GameState::Levels, "the levels"); ticks(30); }

static void testScreens() {

    ticks(8); shot("01_Splash_0"); ticks(16); shot("01_Splash_1");
    press(A_BUTTON); toState(GameState::Title, "the title");
    ticks(8); shot("02_Title_Sliding"); while (game.ticks < 60 || game.ticks % 40 != 32) tick(); shot("02_Title_Cart"); ticks(12); shot("02_Title");
    press(DOWN_BUTTON); ticks(3); expect(cookie.grey, "grey"); shot("02_Title_Grey"); { Cookie c; c.load(); expect(c.grey, "and saved"); }
    while (game.ticks != 210) tick(); shot("02_Title_Hint");
    press(UP_BUTTON); ticks(3); expect(!cookie.grey, "and colour again"); ticks(3000); shot("02_Title_Later");

    tick(A_BUTTON); ticks(6); shot("03_Wipe"); toState(GameState::Levels, "the levels"); ticks(30); shot("04_Levels");
    press(RIGHT_BUTTON); press(DOWN_BUTTON); press(LEFT_BUTTON); press(UP_BUTTON); expect(game.level == 0, "locked levels stay shut");
    press(A_BUTTON); toState(GameState::Play, "the puzzle"); shot("05_Play");

    // Level 1: the key at 1, 2; a plank above from 0, 0; another upright at 0, 1.
    Board &b = game.board;
    expect(b.x == 0 && b.y == 0 && b.selected() == 1, "starts at the top left");
    const Board fresh = b;
    press(RIGHT_BUTTON); expect(b.x == 2 && b.y == 0, "past the whole of a plank"); ticks(3); shot("05_Cursor");
    press(LEFT_BUTTON); expect(b.x == 1, "back on to it");
    tick(A_BUTTON); ticks(3, A_BUTTON); shot("05_Holding");
    tick(A_BUTTON | LEFT_BUTTON); tick(); expect(!b.moves, "it is against the wall");
    tick(A_BUTTON); tick(A_BUTTON | UP_BUTTON); tick(); expect(!b.moves, "only along its length");
    tick(A_BUTTON); tick(A_BUTTON | RIGHT_BUTTON); expect(b.moves == 1 && b.blocks[1].x == 1 && b.x == 2, "it slides, and the cursor with it");
    shot("05_Sliding"); ticks(4); shot("05_Slid");
    tick(A_BUTTON); ticks(60, A_BUTTON | RIGHT_BUTTON); tick(); expect(b.moves == 3 && b.blocks[1].x == 3, "held, it goes on until something is in the way");
    press(B_BUTTON); ticks(8); expect(game.state == GameState::Menu, "B is the menu"); shot("06_Menu");
    press(A_BUTTON); expect(b.moves == 2 && game.state == GameState::Menu, "undo, and it stays open"); press(A_BUTTON); press(A_BUTTON);
    expect(!b.moves && game.state == GameState::Play && !memcmp(b.blocks, fresh.blocks, sizeof(Block) * b.count), "all undone, and the menu shuts");
    press(START_BUTTON); ticks(8); shot("06_Menu_No_Undo"); press(UP_BUTTON); expect(game.line == 1, "undo can't be chosen");
    press(B_BUTTON); expect(game.state == GameState::Play, "B shuts it");

    // More moves than it remembers, then reset.
    while (b.selected() != 1) press(b.y ? UP_BUTTON : LEFT_BUTTON);
    for (int i = 0; i < 1100; i++) { tick(A_BUTTON); tick(A_BUTTON | (i & 1 ? LEFT_BUTTON : RIGHT_BUTTON)); tick(); }
    expect(b.moves == 999 && b.undos == Constants::Undo_Max, "999 is as many as it counts"); ticks(3); shot("05_Many");
    press(SELECT_BUTTON); for (int i = 0; i < Constants::Undo_Max; i++) press(A_BUTTON);
    expect(b.moves == 899 && game.state == GameState::Play, "a hundred undone");
    press(B_BUTTON); press(A_BUTTON); expect(!b.moves && !memcmp(b.blocks, fresh.blocks, sizeof(Block) * b.count), "reset");
    press(B_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); press(A_BUTTON); expect(!cookie.sound, "the sound off"); ticks(6); shot("06_Menu_Sound"); { Cookie c; c.load(); expect(!c.sound, "and saved"); }
    press(A_BUTTON); expect(cookie.sound, "and on"); press(B_BUTTON);

    // With two moves wasted, and then with none.
    while (b.selected() != 1) press(b.y ? UP_BUTTON : LEFT_BUTTON);
    for (uint8_t k : { RIGHT_BUTTON, LEFT_BUTTON }) { tick(A_BUTTON); tick(A_BUTTON | k); tick(); }
    for (const Step &s : answer(0)) { goTo(s.block); tick(A_BUTTON); tick(A_BUTTON | Buttons[(int)s.dir]); tick(); }
    expect(game.state == GameState::Won && cookie.best[0] == 19, "won in 19"); ticks(5); shot("07_Won_1"); ticks(10); shot("07_Won_2"); ticks(60); while (game.ticks % 40 != 20) tick(); shot("07_Won_Over");
    expect(cookie.status[0] == PuzzleStatus::Complete && cookie.status[1] == PuzzleStatus::InProgress && cookie.status[2] == PuzzleStatus::Locked, "the next level opens");
    { Cookie c; c.load(); expect(!memcmp(&c, &cookie, sizeof c), "and saved"); }
    press(B_BUTTON); toState(GameState::Levels, "the levels"); expect(game.level == 1, "on the next"); ticks(30); press(LEFT_BUTTON); ticks(3); shot("04_Levels_One_Done");
    press(A_BUTTON); toState(GameState::Play, "again"); solve(0, ""); expect(cookie.best[0] == 17, "a better best"); ticks(90); while (game.ticks % 40 != 20) tick(); shot("07_Won_Fewest");
    press(B_BUTTON); toState(GameState::Levels, "the levels"); press(LEFT_BUTTON); press(A_BUTTON); toState(GameState::Play, "again");
    while (b.selected() != 1) press(b.y ? UP_BUTTON : LEFT_BUTTON);
    for (uint8_t k : { RIGHT_BUTTON, LEFT_BUTTON }) { tick(A_BUTTON); tick(A_BUTTON | k); tick(); }
    for (const Step &s : answer(0)) { goTo(s.block); tick(A_BUTTON); tick(A_BUTTON | Buttons[(int)s.dir]); tick(); }
    expect(cookie.best[0] == 17, "a worse one doesn't replace it"); ticks(90); while (game.ticks % 40 != 20) tick(); shot("07_Won_Worse");
    press(A_BUTTON); toState(GameState::Play, "the next"); expect(game.level == 1, "level 2");

    // Out by the menu, and clearing.
    press(B_BUTTON); press(DOWN_BUTTON); press(A_BUTTON); toState(GameState::Levels, "out"); ticks(30);
    press(SELECT_BUTTON); ticks(12); shot("08_Clear"); press(B_BUTTON); expect(cookie.completed() == 1, "not cleared");
    press(SELECT_BUTTON); ticks(12); press(A_BUTTON); expect(!cookie.completed() && !game.level, "cleared"); ticks(40);
    press(B_BUTTON); toState(GameState::Title, "the title");

    // Any old buttons, for a quarter of an hour, with every level open.
    for (PuzzleStatus &s : cookie.status) s = PuzzleStatus::Complete;
    uint32_t r = 12345; for (int i = 0; i < 36000; i++) { r = r * 1664525 + 1013904223; const uint8_t k = r >> 24; tick(k < 120 ? 0 : ((1 << (k & 7)) | (k & 32 ? A_BUTTON : 0)) & ~START_BUTTON); expect(b.x < 7 && b.y < 6 && game.level < 40, "in range"); }

}

static void testLevels(int from, int to) {

    for (int i = 0; i < from; i++) { cookie.status[i] = PuzzleStatus::Complete; cookie.best[i] = i % 3 ? 99 : Board::target(i); }
    cookie.status[from] = PuzzleStatus::InProgress; cookie.save(); game.level = from;
    toLevels(); shot("20_Levels_" + std::to_string(from));
    press(A_BUTTON); toState(GameState::Play, "the puzzle");
    for (int level = from; level < to; level++) {
        expect(game.level == level, "one after another");
        const bool look = level % 9 == 4 || level == 27 || level == 36 || level == 39;
        const std::string name = "20_Level_" + std::to_string(level + 1);
        if (look) shot(name);
        solve(level, look ? name : "");
        expect(cookie.best[level] == Board::target(level), "the best is the target");
        ticks(60);
        if (level == 39) { ticks(40); while (game.ticks % 40 != 20) tick(); shot("21_All_Done"); }
        press(A_BUTTON);
        if (level < 39) toState(GameState::Play, "the next");
    }
    if (to == 40) { toState(GameState::Levels, "the levels, after the last"); expect(cookie.completed() == 40, "all done"); ticks(40); shot("21_All_Levels"); }

}

// The board against the Arduboy game's own code, on the same buttons.
static void testRules() {

    long moves = 0, slides = 0, wins = 0;
    for (int level = 0; level < 40; level++) for (int go = 0; go < 50; go++) {
        static Board b; b.load(level);
        static Original o; o.load(b);
        for (int n = 0; n < 1500 && !b.freed(); n++) {
            const int d = fx::rndRange(0, 4); const bool hold = fx::rndRange(0, 2);
            if (!fx::rndRange(0, 12) && b.undos && o.undoCount) { b.undo(); o.undo(); }
            else if (hold) { const uint16_t was = b.moves; b.slide(dirOf(d)); o.slide(d); slides += b.moves != was; }
            else { b.moveCursor(dirOf(d)); o.moveCursor(d); }
            moves++;
            expect(o.same(b), "the same as the Arduboy game, level " + std::to_string(level + 1) + ", after " + std::to_string(n));
        }
        wins += b.freed();
    }

    // And each level's answer, to the door. The cursor is on the far end of each block, as the Arduboy wins when it is off the grid.
    for (int level = 0; level < 40; level++) {
        static Board b; static Original o;
        const std::vector<Step> steps = answer(level);
        b.load(level); o.load(b);
        for (const Step &s : steps) {
            const Block &k = b.blocks[s.block];
            expect(!b.freed() && !o.won(), "not won yet");
            b.x = k.x + (k.upright() ? 0 : k.length() - 1); b.y = k.y + (k.upright() ? k.length() - 1 : 0); o.put(b.x, b.y);
            b.slide(s.dir); o.slide((int)s.dir);
            expect(o.same(b), "the same, on the way out");
        }
        expect(b.freed() && o.won(), "both won"); wins++;
    }

    printf("%ld buttons, %ld slides, %ld won\n", moves, slides, wins);

}

int main(int, char **argv) {
    framebufferGuard();
    chgame.lockstep = -1;                           // run freely: the simulator build starts paused
    const std::string part = argv[1];
    if (part == "rules") testRules();
    else {
        setup();
        if (part == "screens") testScreens(); else if (part == "first") testLevels(0, 20); else testLevels(20, 40);
    }
    printf("%s: %u ticks\n", part.c_str(), chgame.frameCount);
    puts("passed");
}
