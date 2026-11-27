#include "game_functions.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <random>
#include <thread>

// deps needed to handle the terminal interface
#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

using namespace std::chrono_literals;

namespace game
{

float rand_float()
{
    static std::mt19937 rng{std::random_device{}()};
    static std::uniform_real_distribution<float> rand_range(0.0f, 1.0f);

    return rand_range(rng);
}
void clear_screen()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}
void set_terminal_echo(bool enabled)
{
#ifdef _WIN32
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hStdin, &mode);

    if (!enabled)
    {
        mode &= ~ENABLE_ECHO_INPUT;
    }
    else
    {
        mode |= ENABLE_ECHO_INPUT;
    }

    SetConsoleMode(hStdin, mode);
#else
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);

    if (!enabled)
    {
        tty.c_lflag &= ~ECHO;
    }
    else
    {
        tty.c_lflag |= ECHO;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
#endif
}

void print_typed(const std::string &text)
{
    set_terminal_echo(false);
    for (char printable : text)
    {
        char input = std::getchar();

        std::cout << printable;
        std::cout.flush(); // Forces the character to display right away
        std::this_thread::sleep_for(75ms);
    }
}

std::string choose_weapon()
{
    std::cout << "Hello, welcome to my world." << std::endl;
    std::cout << "You should now pick your weapon \033[31;1;4;5m(you are gonna need it)" << std::endl;

    std::string weapon;
    std::string continue_or_not = "yes";

    while (continue_or_not == "yes")
    {
        std::cout << "\033[0mWould you like to choose(rusty kitchen knife,old pistol,creepy broadsword, or "
                     "nothing)(type each to see its qualities)"
                  << std::endl;
        std::getline(std::cin, weapon);
        if (weapon == "rusty kitchen knife" || weapon == "knife")
        {
            std::cout << "stats: damage(12)chance of attack(70%)ammo\033[3m(its rusty)\033[0m" << std::endl;
            std::cout << "do you want to continue looking at the weapons?" << std::endl;
            std::getline(std::cin, continue_or_not);
        }
        else if (weapon == "old pistol" || weapon == "pistol")
        {
            std::cout << "stats: damage(40)chance of attack(\033[3m20%\033[0m)ammo(3 bullets)" << std::endl;
            std::cout << "do you want to continue looking at the weapons?" << std::endl;
            std::getline(std::cin, continue_or_not);
        }
        else if (weapon == "creepy broadsword" || weapon == "broadsword")
        {
            std::cout
                << "stats: damage(\033[35m???\033[0m) chance of attack (\033[35m???\033[0m) ammo(\033[35m???\033[0m)"
                << std::endl;
            std::cout << "do you want to continue looking at the weapons?" << std::endl;
            std::getline(std::cin, continue_or_not);
        }
        else if (weapon == "nothing")
        {
            std::cout << "stats: damage(0) chance of attack (0) ammo(0)" << std::endl;
            std::cout << "YOU CHOSE NOTHING. REALLY? what do you expect its nothing." << std::endl;
            std::cout << "I would recommend choosing something else!(yes/no)" << std::endl;
            std::getline(std::cin, continue_or_not);
        }
        else
        {
            std::cout << "Try again!" << std::endl;
        }
    }

    return weapon;
}

void show_weapon_choice(const std::string &weapon)
{
    if (weapon == "rusty kitchen knife" || weapon == "knife")
    {
        std::cout << "You chose rusty kitchen knife. Better hope it doesn't break." << std::endl;
    }
    else if (weapon == "old pistol" || weapon == "pistol")
    {
        std::cout << "You chose the old pistol. You better hope luck is on your side." << std::endl;
    }
    else if (weapon == "creepy broadsword" || weapon == "broadsword")
    {
        std::cout << "\033[35mYou chose The Creepy Broadsword you must love mystery..\033[0m" << std::endl;
    }
    else if (weapon == "nothing")
    {
        std::cout << "\033[31mYou really chose nothing huh. Well good luck I guess.\033[0m" << std::endl;
    }
}

void choose_area(const std::string &weapon)
{
    std::cout << "" << std::endl;
    std::cout << "" << std::endl;

    std::cout << "\033[31mYou are getting chased down by zombie ducks. \nwhere do you wanna go?\033[0m" << std::endl;

    print_typed("Would you like to choose (The abandoned mines, The island, creeky cave, nothing)");
    std::cout << "\033[30m job \033[0m" << std::endl;

    std::string location;
    std::getline(std::cin, location);

    if (location == "The abandoned mines" || location == "mines" || location == "abandoned mines")
    {
        abandoned_mines();
    }
    else if (location == "The island" || location == "island" || location == "Island")
    {
        the_island();
    }
    else if (location == "creeky cave" || location == "Creeky cave" || location == "cave")
    {
        creeky_cave();
    }
    else if (location == "nothing" || location == "Nothing")
    {
        nothing_area(weapon);
    }
    else
    {
        std::cout << "reload the game right now!" << std::endl;
    }
}

void abandoned_mines()
{
    std::cout << "You chose the mines. You hear the sound of screeching but don't know where it's from" << std::endl;
    std::cout << "There is rail tracks look like there was a crash. There is an abandoned cart." << std::endl;
    std::cout << "Do you wanna go look in the cart or do you wanna go look further?" << std::endl;

    std::string mines_choice;
    std::getline(std::cin, mines_choice);

    std::transform(mines_choice.begin(), mines_choice.end(), mines_choice.begin(), ::tolower);
    while (mines_choice.find("further") == std::string::npos)
    {
        std::cout << "You look into it..." << std::endl;
        std::this_thread::sleep_for(3000ms);
        std::cout << "There was just an isty bisty spider. You are good." << std::endl;
        std::cout << " " << std::endl;
        std::cout << "do you wanna look in the cart again or go further into the cave" << std::endl;
        std::getline(std::cin, mines_choice);
        std::transform(mines_choice.begin(), mines_choice.end(), mines_choice.begin(), ::tolower);
    }

    std::cout << "You go look further.\nThere is the sound of dripping water.\nYou hear a low growl" << std::endl;
    std::cout << "You see what looks like a diamond and go investigate." << std::endl;
    std::cout << " " << std::endl;
    std::cout << "You have fight the golem boss. good luck! Hope you chose the right weapon." << std::endl;
}

void the_island()
{
    std::cout << "You wake up on a beach surrounded by sea stars in the shape of your body... weird" << std::endl;
    std::cout << "The waves move back and forth as if something disturbed them." << std::endl;
    std::cout << "do you wanna take the chance and wait for help or do you wanna walk around" << std::endl;

    std::string island_choice;
    std::getline(std::cin, island_choice);

    std::transform(island_choice.begin(), island_choice.end(), island_choice.begin(), ::tolower);

    if (island_choice.find("help") != std::string::npos)
    {
        std::cout << "You wait for help and get rescued" << std::endl;
    }
    else
    {
        std::cout << "You walk around and find it looks like someone was here" << std::endl;
        std::cout << "The coconuts look eaten.." << std::endl;
        std::this_thread::sleep_for(750ms);
        std::cout << "You ";
        std::this_thread::sleep_for(750ms);
        std::cout << "have ";
        std::this_thread::sleep_for(750ms);
        std::cout << "to ";
        std::this_thread::sleep_for(750ms);
        std::cout << "fight ";
        std::this_thread::sleep_for(750ms);
        std::cout << "the ";
        std::this_thread::sleep_for(750ms);
        std::cout << "Crab ";
        std::this_thread::sleep_for(750ms);
        std::cout << "King" << std::endl;
    }
}

void creeky_cave()
{
    std::cout << ("You chose Creeky Cave. \nYou hear the sound of dripping water.\nYou walk forward to get closer "
                  "to the sound.")
              << std::endl;
    std::cout << ("You turn on your flashlight.. and see you almost fell into water.. it looks pretty deep.")
              << std::endl;
    std::cout << ("do you want to see how far down it goes or look for another place in the cave.") << std::endl;

    std::cout << ("You have to fight the Turtle Muncher!") << std::endl;
}

void nothing_area(const std::string &weapon)
{
    if (weapon == "nothing")
    {
        std::cout << "OH REALLY. You chose nothing again. Shame on you. well you get what you hope for.";
    }
    else
    {
        std::cout << "so you dont wanna play the game? alright then." << std::endl;
    }
}

} // namespace game
