#ifndef CODE_H
#define CODE_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>

enum class PlayerPosition {
    QB, RB, WR, TE, FB, K, P, OL, DL, LB, CB, S, NUM_POSITIONS
};

enum class Error {
    SUCCESS,
    INVALID,
    MISSING,
    UNAVAILABLE,
    NUM_ERRORS
};

struct Player {
    std::string name = "missing";
    std::string team_name = "missing";
    PlayerPosition position = PlayerPosition::NUM_POSITIONS;
    int number = 0;
    int rating = 0;

    // stats
    int pass_att = 0;
    int pass_cmp = 0;
    int rush_att = 0;
    int tds = 0;
    int pass_yds = 0;
    int rush_yds = 0;
};

struct Team {
    std::string name = "missing";
    std::vector<Player> roster;
};

struct Scoreboard {
    int homeScore = 0;
    int awayScore = 0;
};

// ----------- Assignment 07 Functions (pointer-based) -----------
void runPossession(Team* home, Team* away, Scoreboard* board);

// ----------- Assignment 09 Functions -----------
void loadTeam(Team* team, std::ifstream& fin);
std::string chooseOpponent(const std::string& currentTeam,
                           const std::vector<std::string>& teams,
                           int seed);
void saveGameStats(const Team* home, const Team* away);
Error playGame(std::vector<std::string>& teamNames);

void help();
Error displayPlayers(const std::string& teamName);
Error addPlayer(const std::string& teamName,
                const std::string& playerName,
                const std::string& posStr,
                int number,
                int rating);
Error processRosterCommands();

#endif
