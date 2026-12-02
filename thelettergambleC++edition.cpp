//C++ Presents

//The Letter Gamble (C++ Edition)
//Digital slot machine


#include <array>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>

std::array<char, 3> spin_row() {
    const std::array<char, 5> letters = {'A', 'B', 'C', 'D', 'E'};
    return {
        letters[std::rand() % 5],
        letters[std::rand() % 5],
        letters[std::rand() % 5]
    };
}

void print_row(const std::array<char, 3>& row) {
    std::cout << "---------\n";
    std::cout << row[0] << " | " << row[1] << " | " << row[2] << "\n";
    std::cout << "---------\n";
}

int get_payout(const std::array<char, 3>& row, int bet) {
    if (row[0] == row[1] && row[1] == row[2]) {
        if (row[0] == 'A') {
            return bet * 3;
        } else if (row[0] == 'B') {
            return bet * 4;
        } else if (row[0] == 'C') {
            return bet * 5;
        } else if (row[0] == 'D') {
            return bet * 10;
        } else if (row[0] == 'E') {
            return bet * 20;
        }
    }
    return 0;
}

void clear_cin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    int balance = 100;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::cout << "-The Letter Gamble-\n";
    std::cout << "-------------------\n";
    std::cout << "Letters: A B C D E \n";
    std::cout << "-------------------\n";

    while (balance > 0) {
        std::cout << "Current Balance: $" << balance << "\n";
        std::cout << "Place your bets here: ";

        int bet;
        if (!(std::cin >> bet)) {
            std::cout << "wrong bet dude, i said the VALID bet\n";
            clear_cin();
            continue;
        }
        clear_cin();

        if (bet > balance) {
            std::cout << "Insufficient Funds\n";
            continue;
        }

        if (bet <= 0) {
            std::cout << "bet must be GREATER than 0\n";
            continue;
        }

        balance -= bet;

        std::array<char, 3> row = spin_row();
        std::cout << "Spinning...\n\n";
        print_row(row);

        int payout = get_payout(row, bet);

        if (payout > 0) {
            std::cout << "You won $" << payout << ", so GG moment\n";
        } else {
            std::cout << "Sorry, you've lost this round\n";
        }

        balance += payout;

        if (balance <= 0) {
            break;
        }

        std::cout << "Do you want to spin again? (Y/N): ";
        char play_again;
        if (!(std::cin >> play_again)) {
            break;
        }
        clear_cin();

        play_again = static_cast<char>(std::toupper(static_cast<unsigned char>(play_again)));

        if (play_again != 'N') {
            continue;
        }

        if (play_again != 'Y') {
            break;
        }
    }

    std::cout << "Game's over, Your final balance is $" << balance << " and try it again\n";

    return 0;
}


//NOTE - please do not mess or clean this code up because if you do that, this will not work
