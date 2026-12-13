#pragma once

#include "BoardGame_Framework.h"
#include <optional>
#include <memory>
#include <array>
#include <string>
#include <vector>

class WordXOBoard : public  bgf::Board<char>{
    private:
        static constexpr char BLANK = ' ';
        std::vector<std::string> dictionary;
    
    public:
        WordXOBoard();

        bool search_word(const std::string& word) const;
        bool update_board(const bgf::Move<char>& move) override;
        bool undo_move(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordXOMinimaxPlayer : public bgf::Player<char> {
    private:
        int tie_counter = 0;
        bool can_form_word_with_blank(const WordXOBoard& board, char a, char b, char c) const;
        int evaluate(const WordXOBoard& board) const;
        std::vector<bgf::Move<char>> get_smart_moves(const WordXOBoard& board) const;
        int minimax(bgf::Board<char>& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const;

    public:
        WordXOMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};

class WordXOConsoleUI : public bgf::ConsoleUI<char>{
    public:
       WordXOConsoleUI();

       std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
       std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

