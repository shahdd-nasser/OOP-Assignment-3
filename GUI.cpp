#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

#include "BoardGame_Framework.h"
#include "Games/DiamondXO_Game.h"
#include "Games/FiveByFiveXO_Game.h"
#include "Games/FourInARow_Game.h"
#include "Games/InfinityXO_Game.h"
#include "Games/MisereXO_Game.h"
#include "Games/SUS_Game.h"
#include "Games/Tic-Tac-Toe-4x4_Game.h"
#include "Games/WordXO_Game.h"
#include "Games/Pyramid-Tic-Tac-Toe_Game.h"
#include "Games/NumericalXO_Game.h"
#include "Games/MemoryXO_Game.h"


#pragma comment(lib, "Comctl32.lib")

namespace {
constexpr int ID_GAME_LIST = 101, ID_START = 102, ID_P1 = 103, ID_P2 = 104;
constexpr int ID_BACK = 105, ID_WORD_LETTER = 106, ID_NEW = 107, ID_MODE = 108;
const char* GAME_NAMES[] = {
    "Diamond Tic-Tac-Toe", "5x5 Tic-Tac-Toe", "Four-in-a-row",
    "Infinity Tic-Tac-Toe", "Misere Tic-Tac-Toe", "SUS",
    "4x4 Tic-Tac-Toe", "Word Tic-Tac-Toe", "Pyramid Tic-Tac-Toe"
};

HWND g_list = nullptr, g_p1 = nullptr, g_p2 = nullptr, g_letter = nullptr, g_mode = nullptr;
HWND g_start = nullptr, g_back = nullptr, g_new = nullptr;
HWND g_label1 = nullptr, g_label2 = nullptr, g_letterLabel = nullptr, g_modeLabel = nullptr;
HINSTANCE g_instance = nullptr;
bool g_inGame = false;
int g_game = -1;
std::string g_name1 = "Player 1", g_name2 = "Player 2";
std::shared_ptr<bgf::Board<char>> g_board;
std::shared_ptr<bgf::GameEngine<char>> g_engine;
std::shared_ptr<SUSBoard> g_susBoard;
int g_selectedRow = -1, g_selectedCol = -1;
std::string g_hint;
bool g_vsAI = false;

std::string read_control(HWND h, const char* fallback) {
    char b[128]{}; GetWindowTextA(h, b, sizeof(b));
    std::string s(b); return s.empty() ? fallback : s;
}

// Only these games provide their own dedicated Minimax AI classes.
bool supports_ai(int game) {
    return game == 1 || game == 6 || game == 7 || game == 8;
}

void update_mode_options() {
    int selected = (int)SendMessageA(g_list, LB_GETCURSEL, 0, 0);
    bool available = supports_ai(selected);
    ShowWindow(g_modeLabel, available ? SW_SHOW : SW_HIDE);
    ShowWindow(g_mode, available ? SW_SHOW : SW_HIDE);
    if (!available) SendMessageA(g_mode, CB_SETCURSEL, 0, 0);
}

void show_menu(HWND hwnd) {
    g_inGame = false; g_engine.reset(); g_board.reset(); g_susBoard.reset();
    g_selectedRow = g_selectedCol = -1;
    ShowWindow(g_list, SW_SHOW); ShowWindow(g_p1, SW_SHOW); ShowWindow(g_p2, SW_SHOW);
    ShowWindow(g_label1, SW_SHOW); ShowWindow(g_label2, SW_SHOW);
    ShowWindow(g_start, SW_SHOW); ShowWindow(g_back, SW_HIDE); ShowWindow(g_new, SW_HIDE);
    update_mode_options();
    ShowWindow(g_letter, SW_HIDE); ShowWindow(g_letterLabel, SW_HIDE);
    SetWindowTextA(hwnd, "Board Games - Human vs Human");
    InvalidateRect(hwnd, nullptr, TRUE);
}

void start_game(HWND hwnd) {
    int selected = (int)SendMessageA(g_list, LB_GETCURSEL, 0, 0);
    if (selected == LB_ERR) {
        MessageBoxA(hwnd, "Please select one of the nine games.", "Select a game", MB_OK | MB_ICONWARNING); return;
    }
    g_game = selected; g_name1 = read_control(g_p1, "Player 1"); g_name2 = read_control(g_p2, "Player 2");
    g_vsAI = supports_ai(g_game) && SendMessageA(g_mode, CB_GETCURSEL, 0, 0) == 1;
    char p1symbol = 'X', p2symbol = 'O';
    if (g_game == 5) { p1symbol = 'S'; p2symbol = 'U'; }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    players[0] = std::make_shared<bgf::Player<char>>(g_name1, p1symbol, bgf::PlayerType::HUMAN);
    if (!g_vsAI) {
        players[1] = std::make_shared<bgf::Player<char>>(g_name2, p2symbol, bgf::PlayerType::HUMAN);
    } else {
        switch (g_game) {
        case 1: players[1] = std::make_shared<FiveByFiveXOMinimaxPlayer>(g_name2, p2symbol); break;
        case 6: players[1] = std::make_shared<TicTacToeMinimaxPlayer>(g_name2, p2symbol); break;
        case 7: players[1] = std::make_shared<WordXOMinimaxPlayer>(g_name2, p2symbol); break;
        case 8: players[1] = std::make_shared<PyramidMinimaxPlayer>(g_name2, p2symbol); break;
        default: players[1] = std::make_shared<bgf::Player<char>>(g_name2, p2symbol, bgf::PlayerType::HUMAN); break;
        }
    }
    g_susBoard.reset();
    switch (g_game) {
    case 0: g_board = std::make_shared<DiamondXOBoard>(); break;
    case 1: g_board = std::make_shared<FiveByFiveXOBoard>(); break;
    case 2: g_board = std::make_shared<FourInARowBoard>(); break;
    case 3: g_board = std::make_shared<InfinityXOBoard>(); break;
    case 4: g_board = std::make_shared<MisereXOBoard>(); break;
    case 5: g_susBoard = std::make_shared<SUSBoard>(); g_board = g_susBoard; break;
    case 6: g_board = std::make_shared<TicTacToeBoard>(); break;
    case 7: g_board = std::make_shared<WordXOBoard>(); break;
    case 8: g_board = std::make_shared<PyramidBoard>(); break;
    default: return;
    }
    g_engine = std::make_shared<bgf::GameEngine<char>>(g_board, players);
    g_selectedRow = g_selectedCol = -1;
    g_hint = (g_game == 2) ? "Click any cell in the column where you want to drop your piece." :
             (g_game == 6) ? "Click one of your pieces, then an adjacent empty cell." :
             (g_game == 7) ? "Choose a letter above, then click an empty square." :
             (g_game == 5) ? "Place S or U. Score points by completing SUS." :
             (g_game == 8) ? "Click one of the 9 playable positions in the pyramid." : "Click an empty playable cell.";
    g_inGame = true;
    ShowWindow(g_list, SW_HIDE); ShowWindow(g_p1, SW_HIDE); ShowWindow(g_p2, SW_HIDE); ShowWindow(g_start, SW_HIDE);
    ShowWindow(g_mode, SW_HIDE); ShowWindow(g_modeLabel, SW_HIDE);
    ShowWindow(g_back, SW_SHOW); ShowWindow(g_new, SW_SHOW);
    ShowWindow(g_letter, g_game == 7 ? SW_SHOW : SW_HIDE);
    ShowWindow(g_label1, SW_HIDE); ShowWindow(g_label2, SW_HIDE);
    ShowWindow(g_letterLabel, g_game == 7 ? SW_SHOW : SW_HIDE);
    std::string title = std::string(GAME_NAMES[g_game]) + " - " + g_name1 + " vs " + g_name2 + (g_vsAI ? " (AI)" : "");
    SetWindowTextA(hwnd, title.c_str());
    InvalidateRect(hwnd, nullptr, TRUE);
}

bool diamond_cell(int r, int c) { return r+c>=2 && r+c<=6 && r-c<=2 && c-r<=2; }

RECT board_rect() { return RECT{70, 165, 630, 725}; }
void cell_rect(int r, int c, int rows, int cols, RECT& out) {
    RECT b = board_rect();
    int w = (b.right-b.left)/cols, h = (b.bottom-b.top)/rows;
    out = RECT{b.left+c*w+3, b.top+r*h+3, b.left+(c+1)*w-3, b.top+(r+1)*h-3};
}

void draw_text(HDC dc, int x, int y, const std::string& s, int size=18, COLORREF color=RGB(35,43,58), bool bold=false) {
    HFONT f = CreateFontA(size,0,0,0,bold?FW_BOLD:FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,"Segoe UI");
    HFONT old=(HFONT)SelectObject(dc,f); SetBkMode(dc,TRANSPARENT); SetTextColor(dc,color);
    TextOutA(dc,x,y,s.c_str(),(int)s.size()); SelectObject(dc,old); DeleteObject(f);
}

void paint(HWND hwnd, HDC dc) {
    RECT client{}; GetClientRect(hwnd,&client);
    HBRUSH bg=CreateSolidBrush(RGB(247,249,253)); FillRect(dc,&client,bg); DeleteObject(bg);
    if (!g_inGame || !g_engine) {
        draw_text(dc,35,18,"Choose a board game",27,RGB(27,43,70),true);
        draw_text(dc,35,52,"Nine games. AI opponent available in 5x5, 4x4, Word and Pyramid.",15,RGB(95,108,128));
        return;
    }
    draw_text(dc,35,18,GAME_NAMES[g_game],26,RGB(27,43,70),true);
    const auto& current=g_engine->get_current_player();
    std::string turn = "Turn: " + current.get_name() + " (" + current.get_symbol() + ")";
    if (g_engine->get_status()!=bgf::GameStatus::IN_PROGRESS) turn=g_engine->get_status_message();
    draw_text(dc,70,93,turn,20,RGB(36,91,151),true);
    if (g_vsAI) draw_text(dc,470,93,"Human vs AI",14,RGB(120,73,25),true);
    draw_text(dc,70,124,g_hint,14,RGB(90,100,116));
    if (g_game==7) draw_text(dc,420,124,"Selected letter: use the dropdown",13,RGB(90,100,116));
    if (g_susBoard) {
        std::string scores="S score: "+std::to_string(g_susBoard->get_score('S'))+"     U score: "+std::to_string(g_susBoard->get_score('U'));
        draw_text(dc,70,143,scores,15,RGB(120,73,25),true);
    }
    auto matrix=g_engine->get_board().get_display_matrix();
    int rows=(int)matrix.size(), cols=rows?(int)matrix[0].size():0;
    if (!rows || !cols) return;
    RECT b=board_rect();
    for(int r=0;r<rows;++r) for(int c=0;c<cols;++c) {
        RECT cr; cell_rect(r,c,rows,cols,cr);
        bool valid = (g_game==0) ? diamond_cell(r,c) :
                     (g_game==8) ? ((r==0 && c==2) || (r==1 && c>=1 && c<=3) || r==2) : true;
        if (!valid) continue;
        COLORREF fill=RGB(255,255,255);
        if (r==g_selectedRow && c==g_selectedCol) fill=RGB(255,231,170);
        HBRUSH br=CreateSolidBrush(fill); HPEN pen=CreatePen(PS_SOLID,2,RGB(185,198,216));
        HBRUSH oldb=(HBRUSH)SelectObject(dc,br); HPEN oldp=(HPEN)SelectObject(dc,pen);
        RoundRect(dc,cr.left,cr.top,cr.right,cr.bottom,10,10);
        SelectObject(dc,oldb); SelectObject(dc,oldp); DeleteObject(br); DeleteObject(pen);
        char ch=matrix[r][c];
        if(ch!=' ') {
            std::string s(1,ch); SIZE sz{}; GetTextExtentPoint32A(dc,s.c_str(),1,&sz);
            draw_text(dc,(cr.left+cr.right-sz.cx)/2,(cr.top+cr.bottom-30)/2,s,32,ch=='X'?RGB(35,105,180):RGB(205,85,72),true);
        } else if(g_game==2) {
            draw_text(dc,cr.left+cr.right>0?(cr.left+cr.right)/2-5:0,(cr.top+cr.bottom)/2-10,std::to_string(c),15,RGB(160,170,185));
        }
    }
    if (g_engine->get_status()!=bgf::GameStatus::IN_PROGRESS)
        draw_text(dc,70,748,"Game finished. Choose New Game or Back to Menu.",16,RGB(36,130,83),true);
}

void handle_board_click(HWND hwnd, int x, int y) {
    if (!g_engine || g_engine->get_status()!=bgf::GameStatus::IN_PROGRESS) return;
    auto matrix=g_engine->get_board().get_display_matrix();
    int rows=(int)matrix.size(), cols=rows?(int)matrix[0].size():0;
    if (!rows || !cols) return;
    RECT b=board_rect(); if(x<b.left||x>=b.right||y<b.top||y>=b.bottom) return;
    int c=(x-b.left)*cols/(b.right-b.left), r=(y-b.top)*rows/(b.bottom-b.top);
    if(g_game==0 && !diamond_cell(r,c)) return;
    if(g_game==8 && !((r==0 && c==2) || (r==1 && c>=1 && c<=3) || r==2)) return;
    char symbol=g_engine->get_current_player().get_symbol();
    bool accepted=false;
    if(g_game==2) {
        accepted=g_engine->submit_move(bgf::Move<char>(0,c,symbol));
    } else if(g_game==6) {
        if(g_selectedRow<0) {
            if(matrix[r][c]==symbol) { g_selectedRow=r; g_selectedCol=c; g_hint="Now click an adjacent empty destination."; }
        } else {
            accepted=g_engine->submit_move(bgf::Move<char>(r,c,symbol,g_selectedRow,g_selectedCol));
            if(accepted) { g_selectedRow=g_selectedCol=-1; g_hint="Select one of your pieces, then an adjacent empty cell."; }
            else if(matrix[r][c]==symbol) { g_selectedRow=r; g_selectedCol=c; }
        }
    } else if(g_game==7) {
        char letter='A'; int idx=(int)SendMessageA(g_letter,CB_GETCURSEL,0,0); if(idx>=0) letter=(char)('A'+idx);
        accepted=g_engine->submit_move(bgf::Move<char>(r,c,letter));
    } else {
        accepted=g_engine->submit_move(bgf::Move<char>(r,c,symbol));
    }
    if (accepted && g_vsAI && g_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
        g_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if (!g_engine->step_ai()) {
            MessageBoxA(hwnd, "The AI could not find a move. Please check this game's AI implementation.", "AI move unavailable", MB_OK | MB_ICONWARNING);
        }
    }
    if(!accepted && g_game!=6) MessageBeep(MB_ICONWARNING);
    InvalidateRect(hwnd,nullptr,TRUE);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
    case WM_CREATE: {
        g_list=CreateWindowA("LISTBOX","",WS_CHILD|WS_VISIBLE|WS_BORDER|LBS_NOTIFY|WS_VSCROLL,35,95,350,220,hwnd,(HMENU)ID_GAME_LIST,g_instance,nullptr);
        for(const char* n:GAME_NAMES) SendMessageA(g_list,LB_ADDSTRING,0,(LPARAM)n);
        SendMessageA(g_list,LB_SETCURSEL,0,0);
        g_label1=CreateWindowA("STATIC","Player 1 name",WS_CHILD|WS_VISIBLE,420,100,130,22,hwnd,nullptr,g_instance,nullptr);
        g_p1=CreateWindowA("EDIT","Player 1",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,420,125,220,28,hwnd,(HMENU)ID_P1,g_instance,nullptr);
        g_label2=CreateWindowA("STATIC","Player 2 name",WS_CHILD|WS_VISIBLE,420,175,130,22,hwnd,nullptr,g_instance,nullptr);
        g_p2=CreateWindowA("EDIT","Player 2",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,420,200,220,28,hwnd,(HMENU)ID_P2,g_instance,nullptr);
        g_modeLabel=CreateWindowA("STATIC","Opponent type",WS_CHILD|WS_VISIBLE,420,250,150,22,hwnd,nullptr,g_instance,nullptr);
        g_mode=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST|WS_VSCROLL,420,275,190,100,hwnd,(HMENU)ID_MODE,g_instance,nullptr);
        SendMessageA(g_mode,CB_ADDSTRING,0,(LPARAM)"Human vs Human");
        SendMessageA(g_mode,CB_ADDSTRING,0,(LPARAM)"Human vs AI");
        SendMessageA(g_mode,CB_SETCURSEL,0,0);
        g_start=CreateWindowA("BUTTON","Start Game",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,420,335,150,40,hwnd,(HMENU)ID_START,g_instance,nullptr);
        g_back=CreateWindowA("BUTTON","Back to Menu",WS_CHILD|BS_PUSHBUTTON,35,790,145,35,hwnd,(HMENU)ID_BACK,g_instance,nullptr);
        g_new=CreateWindowA("BUTTON","New Game",WS_CHILD|BS_PUSHBUTTON,195,790,120,35,hwnd,(HMENU)ID_NEW,g_instance,nullptr);
        g_letterLabel=CreateWindowA("STATIC","Choose a letter",WS_CHILD,420,100,140,22,hwnd,nullptr,g_instance,nullptr);
        g_letter=CreateWindowA("COMBOBOX","",WS_CHILD|CBS_DROPDOWNLIST|WS_VSCROLL,420,125,90,220,hwnd,(HMENU)ID_WORD_LETTER,g_instance,nullptr);
        for(char c='A';c<='Z';++c){char s[2]={c,0};SendMessageA(g_letter,CB_ADDSTRING,0,(LPARAM)s);} SendMessageA(g_letter,CB_SETCURSEL,0,0);
        ShowWindow(g_back,SW_HIDE); ShowWindow(g_new,SW_HIDE); ShowWindow(g_letter,SW_HIDE); ShowWindow(g_letterLabel,SW_HIDE);
        update_mode_options();
        break; }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_GAME_LIST && HIWORD(wp) == LBN_SELCHANGE) update_mode_options();
        else if(LOWORD(wp)==ID_START) start_game(hwnd);
        else if(LOWORD(wp)==ID_BACK) show_menu(hwnd);
        else if(LOWORD(wp)==ID_NEW) start_game(hwnd);
        break;
    case WM_LBUTTONDOWN: if(g_inGame) handle_board_click(hwnd,LOWORD(lp),HIWORD(lp)); break;
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps); paint(hwnd,dc); EndPaint(hwnd,&ps); return 0; }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(hwnd,msg,wp,lp);
}
}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE,LPSTR,int nCmdShow) {
    g_instance=hInst; INITCOMMONCONTROLSEX ic{sizeof(ic),ICC_STANDARD_CLASSES}; InitCommonControlsEx(&ic);
    WNDCLASSA wc{}; wc.lpfnWndProc=WindowProc; wc.hInstance=hInst; wc.lpszClassName="CS213BoardGamesWindow"; wc.hCursor=LoadCursor(nullptr,IDC_ARROW); wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassA(&wc);
    HWND hwnd=CreateWindowA(wc.lpszClassName,"CS213 Board Games",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,100,60,700,900,nullptr,nullptr,hInst,nullptr);
    if(!hwnd) return 0; ShowWindow(hwnd,nCmdShow); UpdateWindow(hwnd);
    MSG msg{}; while(GetMessageA(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);} return (int)msg.wParam;
}
