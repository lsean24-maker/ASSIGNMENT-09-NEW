#include "code.h"
#include <random>
#include <algorithm>

// ---------------- Helper functions ----------------

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static bool fileExists(const std::string& filename) {
    std::ifstream f(filename);
    return f.good();
}

static PlayerPosition toPosition(const std::string& str) {
    std::string s = trim(str);
    std::transform(s.begin(), s.end(), s.begin(), ::toupper);
    if (s == "QB") return PlayerPosition::QB;
    if (s == "RB") return PlayerPosition::RB;
    if (s == "WR") return PlayerPosition::WR;
    if (s == "TE") return PlayerPosition::TE;
    if (s == "FB") return PlayerPosition::FB;
    if (s == "K")  return PlayerPosition::K;
    if (s == "P")  return PlayerPosition::P;
    if (s == "OL") return PlayerPosition::OL;
    if (s == "DL") return PlayerPosition::DL;
    if (s == "LB") return PlayerPosition::LB;
    if (s == "CB") return PlayerPosition::CB;
    if (s == "S")  return PlayerPosition::S;
    return PlayerPosition::NUM_POSITIONS;
}

static std::string positionToString(PlayerPosition p) {
    switch (p) {
        case PlayerPosition::QB: return "QB";
        case PlayerPosition::RB: return "RB";
        case PlayerPosition::WR: return "WR";
        case PlayerPosition::TE: return "TE";
        case PlayerPosition::FB: return "FB";
        case PlayerPosition::K:  return "K";
        case PlayerPosition::P:  return "P";
        case PlayerPosition::OL: return "OL";
        case PlayerPosition::DL: return "DL";
        case PlayerPosition::LB: return "LB";
        case PlayerPosition::CB: return "CB";
        case PlayerPosition::S:  return "S";
        default: return "UNK";
    }
}

// ---------------- loadTeam() ----------------

void loadTeam(Team* team, std::ifstream& fin) {
    if (!team) return;
    team->roster.clear();

    std::string line;
    while (std::getline(fin, line)) {
        if (trim(line).empty()) continue;

        std::stringstream ss(line);
        std::string name, posS, numS, rateS;
        std::getline(ss, name, ',');
        std::getline(ss, posS, ',');
        std::getline(ss, numS, ',');
        std::getline(ss, rateS, ',');

        Player p;
        p.name = trim(name);
        p.team_name = team->name;
        p.position = toPosition(posS);
        p.number = std::stoi(trim(numS));
        p.rating = std::stoi(trim(rateS));
        team->roster.push_back(p);
    }
}

// ---------------- chooseOpponent() ----------------

std::string chooseOpponent(const std::string& currentTeam,
                           const std::vector<std::string>& teams,
                           int seed) {
    std::vector<std::string> others;
    for (const auto& t : teams)
        if (t != currentTeam) others.push_back(t);

    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(0, others.size() - 1);
    return others[dist(gen)];
}

// ---------------- saveGameStats() ----------------

void saveGameStats(const Team* home, const Team* away) {
    if (!home || !away) return;

    auto writeTeam = [](const Team* team, const std::string& opp, bool homeGame) {
        for (const auto& p : team->roster) {
            std::string file = team->name + "_" + std::to_string(p.number) + ".csv";
            std::ofstream fout(file, std::ios::app);
            if (!fout.is_open()) continue;

            std::string oppName = homeGame ? opp : "@" + opp;
            fout << oppName << ","
                 << p.pass_att << ","
                 << p.pass_cmp << ","
                 << p.rush_att << ","
                 << p.tds << ","
                 << p.pass_yds << ","
                 << p.rush_yds << "\n";
        }
    };

    writeTeam(home, away->name, true);
    writeTeam(away, home->name, false);

    std::cout << "Player statistics are saved.\n";
}

// ---------------- playGame() ----------------

extern void runPossession(Team* home, Team* away, Scoreboard* board);

Error playGame(std::vector<std::string>& teamNames) {
    std::cout << "Choose a team to start the game. Available teams: Ravens, Bills, Chiefs, Texans, 49ers, Cowboys, Lions, Buccaneers.\n";
    std::string name;
    std::getline(std::cin, name);
    name = trim(name);

    auto exists = [&](std::string n) {
        return std::find(teamNames.begin(), teamNames.end(), n) != teamNames.end();
    };

    if (!exists(name)) {
        std::cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    std::cout << "The " << name << "s are successfully selected.\n";

    std::string opp = chooseOpponent(name, teamNames, 7);
    Team home, away;
    home.name = name;
    away.name = opp;

    std::ifstream fin1("teams/" + name + ".csv");
    std::ifstream fin2("teams/" + opp + ".csv");
    if (!fin1 || !fin2) return Error::UNAVAILABLE;

    loadTeam(&home, fin1);
    loadTeam(&away, fin2);

    std::cout << "You are playing against the " << opp << ". \n";
    std::cout << "Press Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);

    Scoreboard s;
    runPossession(&home, &away, &s);

    saveGameStats(&home, &away);
    std::cout << "Game over.\n";
    return Error::SUCCESS;
}

// ---------------- help() ----------------

void help() {
    std::cout << "\n\n";
    std::cout << "Enter \"display\" followed by a team's name to print all players on the team.\n";
    std::cout << "Usage example: \"display Chiefs\"\n\n";
    std::cout << "Enter \"add\" followed by a team's name and the new player’s name, position, jersey number, and rating using the comma symbol as a delimiter.\n";
    std::cout << "Usage example: \"add Chiefs John Doe, QB, 99, 81\"\n\n";
    std::cout << "Enter \"exit\" to stop interaction with rosters.\n\n\n";
}

// ---------------- displayPlayers() ----------------

Error displayPlayers(const std::string& teamName) {
    std::ifstream fin("teams/" + teamName + ".csv");
    if (!fin.good()) {
        std::cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    Team t;
    t.name = teamName;
    loadTeam(&t, fin);

    std::cout << std::left
              << std::setw(25) << "Name"
              << std::setw(10) << "Position"
              << std::setw(10) << "Number"
              << std::setw(10) << "Rating\n";

    for (auto& p : t.roster) {
        std::cout << std::left
                  << std::setw(25) << p.name
                  << std::setw(10) << positionToString(p.position)
                  << std::setw(10) << p.number
                  << std::setw(10) << p.rating << "\n";
    }
    return Error::SUCCESS;
}

// ---------------- addPlayer() ----------------

Error addPlayer(const std::string& teamName,
                const std::string& playerName,
                const std::string& posStr,
                int number,
                int rating) {
    std::ifstream fin("teams/" + teamName + ".csv");
    if (!fin.good()) {
        std::cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    Team t;
    t.name = teamName;
    loadTeam(&t, fin);

    for (auto& p : t.roster)
        if (p.number == number) {
            std::cout << "The jersey number is not available. Please try again.\n";
            return Error::UNAVAILABLE;
        }

    PlayerPosition pos = toPosition(posStr);
    if (pos == PlayerPosition::NUM_POSITIONS || number <= 0 || rating < 0 || rating > 99) {
        std::cout << "The player position, jersey number, or rating is invalid. Please try again.\n";
        return Error::INVALID;
    }

    std::ofstream fout("teams/" + teamName + ".csv", std::ios::app);
    fout << playerName << "," << positionToString(pos) << "," << number << "," << rating << "\n";
    fout.close();

    std::cout << playerName << " is added to the " << teamName << "' roster. \n";
    return Error::SUCCESS;
}

// ---------------- processRosterCommands() ----------------

Error processRosterCommands() {
    std::cout << "Choose from the following commands: help, display, add, exit\n";
    std::string line;
    std::getline(std::cin, line);
    line = trim(line);

    if (line == "help") {
        help();
        return Error::SUCCESS;
    }

    if (line.find("display") == 0) {
        std::string team = trim(line.substr(7));
        if (team.empty()) {
            std::cout << "The team name is missing. Please enter a team name. Type \"help\" for help.\n";
            return Error::MISSING;
        }
        return displayPlayers(team);
    }

    if (line.find("add") == 0) {
        std::stringstream ss(line.substr(3));
        std::string team;
        ss >> team;
        if (team.empty()) {
            std::cout << "The team name is missing. Please enter a team name. Type \"help\" for help.\n";
            return Error::MISSING;
        }

        std::string rest;
        std::getline(ss, rest);
        rest = trim(rest);
        std::vector<std::string> vals;
        std::stringstream sp(rest);
        std::string token;
        while (std::getline(sp, token, ','))
            vals.push_back(trim(token));

        if (vals.size() < 4) {
            std::cout << "The player rating is missing. Please enter a player rating. Type \"help\" for help.\n";
            return Error::MISSING;
        }

        return addPlayer(team, vals[0], vals[1], std::stoi(vals[2]), std::stoi(vals[3]));
    }

    if (line == "exit") {
        std::cout << "You successfully exited the modify roster menu.\n";
        return Error::SUCCESS;
    }

    std::cout << "The command provided is invalid. Please try again.\n";
    return Error::INVALID;
}


