#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define NOMINMAX

#include <windows.h>
#include <windowsx.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "Numerical.h"
#include "MemoryBoard.h"
#include "Pyramid.h"
#include "SUS_TicTacToe.h"
#include "WordTTT_Game.h"
#include "FourInRow.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FiveByFive_Game.h"
#include "FourByFour.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

// ============================================================================
// Constants & Control IDs
// ============================================================================
enum ControlID {
    ID_COMBO_GAME = 101,
    ID_COMBO_P1   = 102,
    ID_COMBO_P2   = 103,
    ID_BTN_START  = 104,
    ID_BTN_PASS   = 105,
    ID_TIMER_AI   = 201
};

enum class GameID {
    NUMERICAL = 0,
    MEMORY,
    PYRAMID,
    SUS,
    WORD,
    FOUR_IN_ROW,
    MISERE,
    DIAMOND,
    FIVE_BY_FIVE,
    FOUR_BY_FOUR
};

static const wchar_t* GAME_NAMES[] = {
    L"1. Numerical Tic-Tac-Toe (Sum 15)",
    L"2. Memory Tic-Tac-Toe (Hidden ?)",
    L"3. Pyramid Tic-Tac-Toe",
    L"4. SUS Tic-Tac-Toe (Score S-U-S)",
    L"5. Word Tic-Tac-Toe (3-Letter Words)",
    L"6. Four-in-a-Row (6x7 Connect 4)",
    L"7. Misere Tic-Tac-Toe (3-in-a-Row Loses)",
    L"8. Diamond Tic-Tac-Toe (Line of 3 + Line of 4)",
    L"9. 5x5 Tic-Tac-Toe (Most 3-in-a-Row)",
    L"10. 4x4 Moving Tic-Tac-Toe"
};

// ============================================================================
// Helpers
// ============================================================================
static std::wstring ToWide(const std::string& s) {
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring ws(len > 0 ? len - 1 : 0, L'\0');
    if (len > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &ws[0], len);
    return ws;
}

// ============================================================================
// Unified Polymorphic Game Controller (Bridges Win32 GUI <-> bgf::GameEngine)
// ============================================================================
struct IGameSession {
    virtual ~IGameSession() = default;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual bool is_valid_cell(int r, int c) const { return true; }
    virtual std::wstring cell_text(int r, int c) const = 0;
    virtual std::wstring status_text() const = 0;
    virtual std::wstring score_text() const { return L""; }
    virtual bool is_over() const = 0;
    virtual bool is_current_human() const = 0;
    virtual bool step_ai() = 0;
    virtual bool handle_cell_click(int r, int c) = 0;
    virtual void handle_key_char(wchar_t ch) {}
    virtual bool handle_pass() { return false; }
    virtual bool can_pass() const { return false; }
    virtual std::vector<std::pair<int, std::wstring>> extra_buttons() const { return {}; }
    virtual void select_extra(int val) {}
    virtual int selected_extra() const { return -1; }
    virtual std::optional<std::pair<int, int>> selected_origin() const { return std::nullopt; }
};

// ----------------------------------------------------------------------------
// Char-based Games Session
// ----------------------------------------------------------------------------
class CharGameSession : public IGameSession {
private:
    GameID id;
    std::shared_ptr<bgf::Board<char>> board;
    std::shared_ptr<bgf::GameEngine<char>> engine;
    char selected_letter = 'A';
    std::optional<std::pair<int, int>> origin_cell = std::nullopt;
    bool dic_missing = false;

public:
    CharGameSession(GameID gid, int p1_mode, int p2_mode) : id(gid) {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        char s1 = (gid == GameID::SUS) ? 'S' : (gid == GameID::WORD ? '1' : 'X');
        char s2 = (gid == GameID::SUS) ? 'U' : (gid == GameID::WORD ? '2' : 'O');
        std::string n1 = (gid == GameID::SUS) ? "Player S" : (gid == GameID::WORD ? "Player 1" : "Player X");
        std::string n2 = (gid == GameID::SUS) ? "Player U" : (gid == GameID::WORD ? "Player 2" : "Player O");

        auto make_player = [&](int mode, const std::string& name, char sym) -> std::shared_ptr<bgf::Player<char>> {
            if (mode == 0) {
                return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
            }
            if (mode == 2) {
                if (gid == GameID::SUS) return std::make_shared<SUSMinimaxPlayer>(name + " (AI)", sym);
                if (gid == GameID::WORD) return std::make_shared<WordSmartPlayer>(name + " (AI)", sym);
                if (gid == GameID::FOUR_IN_ROW) return std::make_shared<FourInRowMinimaxPlayer>(name + " (AI)", sym);
                if (gid == GameID::FIVE_BY_FIVE) return std::make_shared<FiveByFiveSmartPlayer>(name + " (AI)", sym);
            }
            if (gid == GameID::WORD) return std::make_shared<WordRandomPlayer>(name + " (Bot)", sym);
            if (gid == GameID::FOUR_BY_FOUR) return std::make_shared<FourByFourRandomPlayer>(name + " (Bot)", sym);
            return std::make_shared<bgf::RandomPlayer<char>>(name + " (Bot)", sym);
        };

        switch (gid) {
        case GameID::MEMORY:
            board = std::make_shared<MemoryBoard>();
            break;
        case GameID::PYRAMID:
            board = std::make_shared<PyramidBoard>();
            break;
        case GameID::SUS:
            board = std::make_shared<SUSBoard>();
            break;
        case GameID::WORD: {
            auto dict = std::make_shared<WordDictionary>();
            if (!dict->load_first_available({ "dic.txt", "../dic.txt", "../../dic.txt", "../../../dic.txt" })) {
                dic_missing = true;
            }
            board = std::make_shared<WordBoard>(dict);
            break;
        }
        case GameID::FOUR_IN_ROW:
            board = std::make_shared<FourInRowBoard>();
            break;
        case GameID::MISERE:
            board = std::make_shared<MisereBoard>();
            break;
        case GameID::DIAMOND:
            board = std::make_shared<DiamondBoard>();
            break;
        case GameID::FIVE_BY_FIVE:
            board = std::make_shared<FiveByFiveBoard>();
            break;
        case GameID::FOUR_BY_FOUR:
        default:
            board = std::make_shared<FourByFourBoard>();
            break;
        }

        players[0] = make_player(p1_mode, n1, s1);
        players[1] = make_player(p2_mode, n2, s2);
        engine = std::make_shared<bgf::GameEngine<char>>(board, players, nullptr);
    }

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    bool is_valid_cell(int r, int c) const override {
        if (id == GameID::PYRAMID) {
            if (r == 0) return c == 2;
            if (r == 1) return c >= 1 && c <= 3;
            if (r == 2) return c >= 0 && c <= 4;
            return false;
        }
        if (id == GameID::DIAMOND) {
            return std::abs(r - 2) + std::abs(c - 2) <= 2;
        }
        return true;
    }

    std::wstring cell_text(int r, int c) const override {
        if (!is_valid_cell(r, c)) return L"";
        // Reveal true board when Memory game ends
        char ch = (id == GameID::MEMORY && !is_over())
            ? board->get_display_matrix()[r][c]
            : board->get_cell(r, c);
        if (ch == ' ' || ch == '.' || ch == '\0') return L"";
        return std::wstring(1, static_cast<wchar_t>(ch));
    }

    std::wstring status_text() const override {
        if (dic_missing) {
            return L"Error: dic.txt not found! Put dic.txt next to the .exe file.";
        }
        if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) {
            return ToWide(engine->get_status_message());
        }
        const auto& cur = engine->get_current_player();
        std::wstring s = ToWide(cur.get_name());
        if (id == GameID::WORD) {
            s += L" | Selected Letter: [";
            s += static_cast<wchar_t>(selected_letter);
            s += L"] (Click letter below or type A-Z, then click cell)";
        } else if (id == GameID::FOUR_BY_FOUR) {
            s += L" (";
            s += static_cast<wchar_t>(cur.get_symbol());
            s += L") | ";
            if (origin_cell) {
                s += L"Selected (" + std::to_wstring(origin_cell->first) + L"," +
                     std::to_wstring(origin_cell->second) + L") -> Click adjacent empty cell";
            } else {
                s += L"Click one of your pieces to move it";
            }
        } else {
            s += L" (";
            s += static_cast<wchar_t>(cur.get_symbol());
            s += L")'s turn";
        }
        return s;
    }

    std::wstring score_text() const override {
        if (id == GameID::SUS) {
            auto* sb = dynamic_cast<SUSBoard*>(board.get());
            if (sb) {
                return L"Score  |  Player S: " + std::to_wstring(sb->get_score_s()) +
                       L"    Player U: " + std::to_wstring(sb->get_score_u());
            }
        } else if (id == GameID::FIVE_BY_FIVE) {
            auto* fb = dynamic_cast<FiveByFiveBoard*>(board.get());
            if (fb) {
                return L"3-in-a-Row Score  |  X: " + std::to_wstring(fb->count_sequences('X')) +
                       L"    O: " + std::to_wstring(fb->count_sequences('O')) +
                       L"    (Moves: " + std::to_wstring(fb->get_n_moves()) + L"/24)";
            }
        }
        return L"";
    }

    bool is_over() const override {
        return dic_missing || engine->get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    bool is_current_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    bool step_ai() override {
        if (is_over() || is_current_human()) return false;
        return engine->step_ai();
    }

    bool handle_cell_click(int r, int c) override {
        if (is_over() || !is_current_human() || !is_valid_cell(r, c)) return false;
        char sym = engine->get_current_player().get_symbol();

        if (id == GameID::FOUR_IN_ROW) {
            // Drop piece to lowest empty row in column c
            for (int row = rows() - 1; row >= 0; --row) {
                if (board->get_cell(row, c) == ' ') {
                    return engine->submit_move(bgf::Move<char>(row, c, sym));
                }
            }
            return false;
        }

        if (id == GameID::WORD) {
            return engine->submit_move(bgf::Move<char>(r, c, selected_letter));
        }

        if (id == GameID::FOUR_BY_FOUR) {
            if (board->get_cell(r, c) == sym) {
                origin_cell = std::make_pair(r, c);
                return true; // Refresh highlight
            }
            if (origin_cell) {
                bool ok = engine->submit_move(
                    bgf::Move<char>(r, c, sym, origin_cell->first, origin_cell->second));
                if (ok) origin_cell = std::nullopt;
                return ok;
            }
            return false;
        }

        return engine->submit_move(bgf::Move<char>(r, c, sym));
    }

    void handle_key_char(wchar_t ch) override {
        if (id == GameID::WORD) {
            if (ch >= L'a' && ch <= L'z') selected_letter = static_cast<char>(ch - L'a' + L'A');
            else if (ch >= L'A' && ch <= L'Z') selected_letter = static_cast<char>(ch);
        }
    }

    bool can_pass() const override {
        if (id != GameID::FOUR_BY_FOUR || is_over() || !is_current_human()) return false;
        char sym = engine->get_current_player().get_symbol();
        return board->get_valid_moves(sym).empty();
    }

    bool handle_pass() override {
        if (!can_pass()) return false;
        char sym = engine->get_current_player().get_symbol();
        origin_cell = std::nullopt;
        return engine->submit_move(bgf::Move<char>(-1, -1, sym));
    }

    std::vector<std::pair<int, std::wstring>> extra_buttons() const override {
        if (id != GameID::WORD) return {};
        std::vector<std::pair<int, std::wstring>> btns;
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            btns.emplace_back(static_cast<int>(ch), std::wstring(1, static_cast<wchar_t>(ch)));
        }
        return btns;
    }

    void select_extra(int val) override {
        if (id == GameID::WORD && val >= 'A' && val <= 'Z') {
            selected_letter = static_cast<char>(val);
        }
    }

    int selected_extra() const override {
        return (id == GameID::WORD) ? static_cast<int>(selected_letter) : -1;
    }

    std::optional<std::pair<int, int>> selected_origin() const override {
        return origin_cell;
    }
};

// ----------------------------------------------------------------------------
// Int-based Game Session (Numerical Tic-Tac-Toe)
// ----------------------------------------------------------------------------
class NumGameSession : public IGameSession {
private:
    std::shared_ptr<NumBoard> board;
    std::shared_ptr<bgf::GameEngine<int>> engine;
    int chosen_num = -1;

    void sync_default_choice() {
        const auto& avail = board->available_numbers();
        if (avail.empty()) {
            chosen_num = -1;
            return;
        }
        if (std::find(avail.begin(), avail.end(), chosen_num) == avail.end()) {
            chosen_num = avail.front();
        }
    }

public:
    NumGameSession(int p1_mode, int p2_mode) {
        board = std::make_shared<NumBoard>();
        std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
        players[0] = (p1_mode == 0)
            ? std::make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN)
            : std::make_shared<bgf::RandomPlayer<int>>("Player 1 (Bot)", 1);
        players[1] = (p2_mode == 0)
            ? std::make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN)
            : std::make_shared<bgf::RandomPlayer<int>>("Player 2 (Bot)", 2);

        engine = std::make_shared<bgf::GameEngine<int>>(board, players, nullptr);
        sync_default_choice();
    }

    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::wstring cell_text(int r, int c) const override {
        int val = board->get_cell(r, c);
        return (val == 0) ? L"" : std::to_wstring(val);
    }

    std::wstring status_text() const override {
        if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) {
            return ToWide(engine->get_status_message());
        }
        std::wstring s = ToWide(engine->get_current_player().get_name());
        if (chosen_num != -1) {
            s += L" | Selected Number: [" + std::to_wstring(chosen_num) + L"] -> Click an empty cell";
        }
        return s;
    }

    bool is_over() const override {
        return engine->get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    bool is_current_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    bool step_ai() override {
        if (is_over() || is_current_human()) return false;
        bool ok = engine->step_ai();
        sync_default_choice();
        return ok;
    }

    bool handle_cell_click(int r, int c) override {
        if (is_over() || !is_current_human() || chosen_num == -1) return false;
        bool ok = engine->submit_move(bgf::Move<int>(r, c, chosen_num));
        if (ok) sync_default_choice();
        return ok;
    }

    void handle_key_char(wchar_t ch) override {
        if (ch >= L'1' && ch <= L'9') {
            int num = ch - L'0';
            const auto& avail = board->available_numbers();
            if (std::find(avail.begin(), avail.end(), num) != avail.end()) {
                chosen_num = num;
            }
        }
    }

    std::vector<std::pair<int, std::wstring>> extra_buttons() const override {
        std::vector<std::pair<int, std::wstring>> btns;
        if (is_over() || !is_current_human()) return btns;
        for (int num : board->available_numbers()) {
            btns.emplace_back(num, std::to_wstring(num));
        }
        return btns;
    }

    void select_extra(int val) override { chosen_num = val; }
    int selected_extra() const override { return chosen_num; }
};

// ============================================================================
// Global GUI State & Layout Hit-Testing
// ============================================================================
struct ExtraBtnRect {
    int value;
    RECT rc;
};

static HWND g_hwnd = nullptr;
static HWND g_comboGame = nullptr;
static HWND g_comboP1 = nullptr;
static HWND g_comboP2 = nullptr;
static HWND g_btnStart = nullptr;
static HWND g_btnPass = nullptr;

static std::unique_ptr<IGameSession> g_session;
static std::vector<std::vector<RECT>> g_cellRects;
static std::vector<ExtraBtnRect> g_extraRects;

static void StartNewGame() {
    if (!g_hwnd) return;
    KillTimer(g_hwnd, ID_TIMER_AI);

    int gameIdx = static_cast<int>(SendMessageW(g_comboGame, CB_GETCURSEL, 0, 0));
    int p1Idx   = static_cast<int>(SendMessageW(g_comboP1, CB_GETCURSEL, 0, 0));
    int p2Idx   = static_cast<int>(SendMessageW(g_comboP2, CB_GETCURSEL, 0, 0));

    if (gameIdx < 0) gameIdx = 0;
    if (p1Idx < 0) p1Idx = 0;
    if (p2Idx < 0) p2Idx = 0;

    GameID gid = static_cast<GameID>(gameIdx);
    if (gid == GameID::NUMERICAL) {
        g_session = std::make_unique<NumGameSession>(p1Idx, p2Idx);
    } else {
        g_session = std::make_unique<CharGameSession>(gid, p1Idx, p2Idx);
    }

    ShowWindow(g_btnPass, g_session->can_pass() ? SW_SHOW : SW_HIDE);
    InvalidateRect(g_hwnd, nullptr, TRUE);

    if (!g_session->is_over() && !g_session->is_current_human()) {
        SetTimer(g_hwnd, ID_TIMER_AI, 350, nullptr);
    }
}

static void DrawRoundedBox(HDC hdc, RECT rc, COLORREF fill, COLORREF border, int radius = 10) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 2, border);
    HGDIOBJ oldB = SelectObject(hdc, brush);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(brush);
    DeleteObject(pen);
}

static void RenderWindow(HWND hwnd, HDC hdc) {
    RECT client;
    GetClientRect(hwnd, &client);
    int W = client.right - client.left;
    int H = client.bottom - client.top;

    // Double buffering to prevent flicker
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, W, H);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    // Background
    HBRUSH bgBrush = CreateSolidBrush(RGB(24, 28, 36));
    FillRect(memDC, &client, bgBrush);
    DeleteObject(bgBrush);

    // Header bar background
    RECT headerRc = { 0, 0, W, 92 };
    HBRUSH hdrBrush = CreateSolidBrush(RGB(33, 39, 50));
    FillRect(memDC, &headerRc, hdrBrush);
    DeleteObject(hdrBrush);

    SetBkMode(memDC, TRANSPARENT);
    HFONT uiFont = CreateFontW(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(memDC, uiFont);

    SetTextColor(memDC, RGB(180, 192, 210));
    TextOutW(memDC, 20, 10, L"Select Game:", 12);
    TextOutW(memDC, 340, 10, L"Player 1:", 9);
    TextOutW(memDC, 490, 10, L"Player 2:", 9);

    if (!g_session) {
        SelectObject(memDC, oldFont);
        DeleteObject(uiFont);
        BitBlt(hdc, 0, 0, W, H, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldBmp);
        DeleteObject(memBmp);
        DeleteDC(memDC);
        return;
    }

    // Status Banner
    HFONT statusFont = CreateFontW(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    SelectObject(memDC, statusFont);

    COLORREF statusColor = g_session->is_over() ? RGB(102, 224, 146) : RGB(240, 244, 250);
    SetTextColor(memDC, statusColor);
    RECT statusRc = { 20, 104, W - 20, 136 };
    std::wstring stText = g_session->status_text();
    DrawTextW(memDC, stText.c_str(), -1, &statusRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // Optional Score Banner (SUS / 5x5)
    std::wstring scText = g_session->score_text();
    int boardTop = 148;
    if (!scText.empty()) {
        SelectObject(memDC, uiFont);
        SetTextColor(memDC, RGB(255, 205, 96));
        RECT scRc = { 20, 138, W - 20, 162 };
        DrawTextW(memDC, scText.c_str(), -1, &scRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        boardTop = 172;
    }

    // Extra Picker Area (Numbers for Numerical, A-Z for Word)
    auto extras = g_session->extra_buttons();
    int extraAreaHeight = extras.empty() ? 24 : (extras.size() > 10 ? 115 : 70);
    int boardBottom = H - extraAreaHeight - 16;
    int availH = std::max(120, boardBottom - boardTop);
    int availW = std::max(120, W - 80);

    int R = g_session->rows();
    int C = g_session->cols();
    int gap = 8;
    int cellSize = std::min((availW - gap * (C - 1)) / C, (availH - gap * (R - 1)) / R);
    cellSize = std::max(36, std::min(115, cellSize));

    int gridW = C * cellSize + (C - 1) * gap;
    int gridH = R * cellSize + (R - 1) * gap;
    int startX = (W - gridW) / 2;
    int startY = boardTop + (availH - gridH) / 2;

    g_cellRects.assign(R, std::vector<RECT>(C, RECT{ 0, 0, 0, 0 }));

    HFONT cellFont = CreateFontW(std::max(20, cellSize / 2), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    SelectObject(memDC, cellFont);

    auto selOrigin = g_session->selected_origin();

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (!g_session->is_valid_cell(r, c)) continue;

            RECT rc;
            rc.left   = startX + c * (cellSize + gap);
            rc.top    = startY + r * (cellSize + gap);
            rc.right  = rc.left + cellSize;
            rc.bottom = rc.top + cellSize;
            g_cellRects[r][c] = rc;

            std::wstring txt = g_session->cell_text(r, c);
            bool isSelected = (selOrigin && selOrigin->first == r && selOrigin->second == c);

            COLORREF fill = RGB(42, 50, 65);
            COLORREF border = isSelected ? RGB(255, 200, 70) : RGB(68, 80, 102);
            if (!txt.empty()) {
                fill = RGB(52, 62, 82);
            }
            DrawRoundedBox(memDC, rc, fill, border, 12);

            if (!txt.empty()) {
                COLORREF txtCol = RGB(235, 240, 248);
                if (txt == L"X" || txt == L"S") txtCol = RGB(92, 184, 255);
                else if (txt == L"O" || txt == L"U") txtCol = RGB(255, 118, 118);
                else if (txt == L"?") txtCol = RGB(255, 205, 96);
                else if (txt[0] >= L'1' && txt[0] <= L'9') {
                    int n = txt[0] - L'0';
                    txtCol = (n % 2 != 0) ? RGB(92, 184, 255) : RGB(255, 118, 118);
                }
                SetTextColor(memDC, txtCol);
                DrawTextW(memDC, txt.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
    }

    // Draw Extra Buttons (Numbers 1..9 or Letters A..Z)
    g_extraRects.clear();
    if (!extras.empty()) {
        SelectObject(memDC, uiFont);
        int perRow = (extras.size() > 10) ? 13 : static_cast<int>(extras.size());
        int btnW = (extras.size() > 10) ? 42 : 48;
        int btnH = 38;
        int btnGap = 6;
        int totalRows = (static_cast<int>(extras.size()) + perRow - 1) / perRow;
        int baseY = H - (totalRows * btnH + (totalRows - 1) * btnGap) - 18;
        int selVal = g_session->selected_extra();

        for (size_t i = 0; i < extras.size(); ++i) {
            int rowIdx = static_cast<int>(i) / perRow;
            int colIdx = static_cast<int>(i) % perRow;
            int itemsInThisRow = std::min(perRow, static_cast<int>(extras.size()) - rowIdx * perRow);
            int rowW = itemsInThisRow * btnW + (itemsInThisRow - 1) * btnGap;
            int rowStartX = (W - rowW) / 2;

            RECT brc;
            brc.left   = rowStartX + colIdx * (btnW + btnGap);
            brc.top    = baseY + rowIdx * (btnH + btnGap);
            brc.right  = brc.left + btnW;
            brc.bottom = brc.top + btnH;

            bool active = (extras[i].first == selVal);
            COLORREF bFill = active ? RGB(56, 132, 244) : RGB(44, 52, 68);
            COLORREF bBord = active ? RGB(140, 195, 255) : RGB(75, 88, 112);
            DrawRoundedBox(memDC, brc, bFill, bBord, 8);

            SetTextColor(memDC, RGB(255, 255, 255));
            DrawTextW(memDC, extras[i].second.c_str(), -1, &brc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            g_extraRects.push_back({ extras[i].first, brc });
        }
    }

    SelectObject(memDC, oldFont);
    DeleteObject(cellFont);
    DeleteObject(statusFont);
    DeleteObject(uiFont);

    BitBlt(hdc, 0, 0, W, H, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

// ============================================================================
// Window Procedure
// ============================================================================
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HFONT ctrlFont = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

        g_comboGame = CreateWindowW(L"COMBOBOX", nullptr,
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
            20, 34, 305, 320, hwnd, (HMENU)ID_COMBO_GAME, nullptr, nullptr);

        for (const auto* name : GAME_NAMES) {
            SendMessageW(g_comboGame, CB_ADDSTRING, 0, (LPARAM)name);
        }
        SendMessageW(g_comboGame, CB_SETCURSEL, 0, 0);

        g_comboP1 = CreateWindowW(L"COMBOBOX", nullptr,
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
            340, 34, 135, 140, hwnd, (HMENU)ID_COMBO_P1, nullptr, nullptr);
        SendMessageW(g_comboP1, CB_ADDSTRING, 0, (LPARAM)L"Human");
        SendMessageW(g_comboP1, CB_ADDSTRING, 0, (LPARAM)L"Random Bot");
        SendMessageW(g_comboP1, CB_ADDSTRING, 0, (LPARAM)L"Smart AI");
        SendMessageW(g_comboP1, CB_SETCURSEL, 0, 0);

        g_comboP2 = CreateWindowW(L"COMBOBOX", nullptr,
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
            490, 34, 135, 140, hwnd, (HMENU)ID_COMBO_P2, nullptr, nullptr);
        SendMessageW(g_comboP2, CB_ADDSTRING, 0, (LPARAM)L"Human");
        SendMessageW(g_comboP2, CB_ADDSTRING, 0, (LPARAM)L"Random Bot");
        SendMessageW(g_comboP2, CB_ADDSTRING, 0, (LPARAM)L"Smart AI");
        SendMessageW(g_comboP2, CB_SETCURSEL, 2, 0);

        g_btnStart = CreateWindowW(L"BUTTON", L"Start / Reset",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            645, 33, 120, 28, hwnd, (HMENU)ID_BTN_START, nullptr, nullptr);

        g_btnPass = CreateWindowW(L"BUTTON", L"Pass Turn",
            WS_CHILD | BS_PUSHBUTTON,
            775, 33, 95, 28, hwnd, (HMENU)ID_BTN_PASS, nullptr, nullptr);

        SendMessageW(g_comboGame, WM_SETFONT, (WPARAM)ctrlFont, TRUE);
        SendMessageW(g_comboP1, WM_SETFONT, (WPARAM)ctrlFont, TRUE);
        SendMessageW(g_comboP2, WM_SETFONT, (WPARAM)ctrlFont, TRUE);
        SendMessageW(g_btnStart, WM_SETFONT, (WPARAM)ctrlFont, TRUE);
        SendMessageW(g_btnPass, WM_SETFONT, (WPARAM)ctrlFont, TRUE);

        g_hwnd = hwnd;
        StartNewGame();
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        if (id == ID_BTN_START || (id == ID_COMBO_GAME && code == CBN_SELCHANGE)) {
            StartNewGame();
            SetFocus(hwnd);
        } else if (id == ID_BTN_PASS && g_session) {
            if (g_session->handle_pass()) {
                ShowWindow(g_btnPass, g_session->can_pass() ? SW_SHOW : SW_HIDE);
                InvalidateRect(hwnd, nullptr, FALSE);
                if (!g_session->is_over() && !g_session->is_current_human()) {
                    SetTimer(hwnd, ID_TIMER_AI, 350, nullptr);
                }
            }
            SetFocus(hwnd);
        }
        return 0;
    }

    case WM_LBUTTONDOWN: {
        SetFocus(hwnd);
        if (!g_session) return 0;

        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };

        // Check extra buttons first (numbers / letters)
        for (const auto& eb : g_extraRects) {
            if (PtInRect(&eb.rc, pt)) {
                g_session->select_extra(eb.value);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
        }

        // Check board cells
        for (int r = 0; r < static_cast<int>(g_cellRects.size()); ++r) {
            for (int c = 0; c < static_cast<int>(g_cellRects[r].size()); ++c) {
                if (PtInRect(&g_cellRects[r][c], pt)) {
                    if (g_session->handle_cell_click(r, c)) {
                        ShowWindow(g_btnPass, g_session->can_pass() ? SW_SHOW : SW_HIDE);
                        InvalidateRect(hwnd, nullptr, FALSE);
                        if (!g_session->is_over() && !g_session->is_current_human()) {
                            SetTimer(hwnd, ID_TIMER_AI, 350, nullptr);
                        }
                    }
                    return 0;
                }
            }
        }
        return 0;
    }

    case WM_CHAR: {
        if (g_session) {
            g_session->handle_key_char(static_cast<wchar_t>(wParam));
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }

    case WM_TIMER: {
        if (wParam == ID_TIMER_AI && g_session) {
            if (!g_session->is_over() && !g_session->is_current_human()) {
                g_session->step_ai();
                ShowWindow(g_btnPass, g_session->can_pass() ? SW_SHOW : SW_HIDE);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            if (g_session->is_over() || g_session->is_current_human()) {
                KillTimer(hwnd, ID_TIMER_AI);
            }
        }
        return 0;
    }

    case WM_ERASEBKGND:
        return 1; // Handled in double-buffered WM_PAINT

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RenderWindow(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, ID_TIMER_AI);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// Entry Point (Works both as Windows Subsystem and Console Subsystem)
// ============================================================================
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(24, 28, 36));
    wc.lpszClassName = L"BoardGameFrameworkGUI";
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        L"BoardGameFrameworkGUI",
        L"CS213 Board Game Framework - All 10 Games GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 920, 740,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}

int main() {
    return wWinMain(GetModuleHandleW(nullptr), nullptr, nullptr, SW_SHOWDEFAULT);
}
