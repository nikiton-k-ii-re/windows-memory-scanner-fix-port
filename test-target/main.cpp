#include <cstring>
#include <iostream>
#include <windows.h>

struct Player {
    char name[16];
    int health;
    float speed;
    double money;
};

void PrintPlayer(const Player& player) {
    std::cout << std::endl;
    std::cout << "Process ID: " << GetCurrentProcessId() << std::endl;
    std::cout << "Player object address: " << &player << std::endl;
    std::cout << "Name   address: " << static_cast<const void*>(player.name) << " | value: " << player.name << std::endl;
    std::cout << "Health address: " << &player.health << " | value: " << player.health << std::endl;
    std::cout << "Speed  address: " << &player.speed << " | value: " << player.speed << std::endl;
    std::cout << "Money  address: " << &player.money << " | value: " << player.money << std::endl;
}

void PrintMenu() {
    std::cout << std::endl;
    std::cout << "=============== Memory Data Target ===============" << std::endl;
    std::cout << "  1) Print values and addresses" << std::endl;
    std::cout << "  2) Set health" << std::endl;
    std::cout << "  3) Set speed" << std::endl;
    std::cout << "  4) Set money" << std::endl;
    std::cout << "  5) Set name" << std::endl;
    std::cout << "  6) Apply test change (-25 health, +0.5 speed, +10.0 money)" << std::endl;
    std::cout << "  7) Reset defaults" << std::endl;
    std::cout << "  0) Exit" << std::endl;
    std::cout << "Choice: ";
}

void ResetPlayer(Player& player) {
    strcpy_s(player.name, "Dave");
    player.health = 100;
    player.speed = 3.5f;
    player.money = 42.23;
}

void SetName(Player& player) {
    std::string newName;

    std::cout << "Enter name, max 15 chars: ";
    std::cin >> newName;

    if (newName.size() > 15) {
        newName = newName.substr(0, 15);
    }

    strcpy_s(player.name, newName.c_str());
}

int main() {
    Player player;
    ResetPlayer(player);
    PrintPlayer(player);

    int choice = -1;

    while (choice != 0) {
        PrintMenu();
        std::cin >> choice;

        if (choice == 1) {
            PrintPlayer(player);
        } else if (choice == 2) {
            std::cout << "Enter health: ";
            std::cin >> player.health;
            PrintPlayer(player);
        } else if (choice == 3) {
            std::cout << "Enter speed: ";
            std::cin >> player.speed;
            PrintPlayer(player);
        } else if (choice == 4) {
            std::cout << "Enter money: ";
            std::cin >> player.money;
            PrintPlayer(player);
        } else if (choice == 5) {
            SetName(player);
            PrintPlayer(player);
        } else if (choice == 6) {
            player.health -= 25;
            player.speed += 0.5f;
            player.money += 10.0;
            PrintPlayer(player);
        } else if (choice == 7) {
            ResetPlayer(player);
            PrintPlayer(player);
        } else if (choice != 0) {
            std::cout << "Invalid choice" << std::endl;
        }
    }
}
