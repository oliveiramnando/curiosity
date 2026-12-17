#include <stdio.h>
#include <iostream>
#include <sstream>
#include <string>

struct Order 
{
    int price;
    int shares;
};

enum class Command 
{
    Buy,
    Sell,
};

const std::unordered_map<std::string, Command> commands 
{
    { "buy", Command::Buy },
    { "sell", Command::Sell },
};

int main() 
{
    std::cout << "Limit order book" << std::endl;

    std::string line;

    while (true) 
    {
        std::getline(std::cin, line);
        std::istringstream stream(line);

        std::string command;
        int price{};
        int shares{};

        stream >> command >> price >> shares;

        if (auto it = commands.find(command); it != commands.end())
        {
            switch (it->second) 
            {
                case Command::Buy:
                    break;
                case Command::Sell:
                    break;
            }
        } 
        else 
        {
            std::cout << "invalid command" << std::endl;
        }

    }
    
    return 0;
}


