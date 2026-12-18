#include <stdio.h>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Order 
{
    int price;
    int shares;
};

enum class Command 
{
    Buy,
    Sell,
    List,
};

const std::unordered_map<std::string, Command> commands 
{
    { "buy", Command::Buy },
    { "sell", Command::Sell },
    { "list", Command::List },
};

int main() 
{
    std::cout << "Limit order book" << std::endl;

    std::string line;

    std::vector<Order> buys;
    std::vector<Order> sells;

    while (true) 
    {
        std::getline(std::cin, line);
        std::istringstream stream(line);

        std::vector<std::string> args;
        std::string command;
        int price{};
        int shares{};

        // if (!(stream >> command >> price >> shares))
        // {
        //     std::cout << "Invalid input" << std::endl;
        //     continue;
        // }
        std::string val{};
        while (stream >> val) 
        {
            args.push_back(val);
        }

        if (args.empty())
        {
            continue;
        }
        command = args[0];


        if (auto it = commands.find(command); it != commands.end())
        {
            switch (it->second) 
            {
                case Command::Buy:
                { 
                    if (args.size() != 3) 
                    {
                        std::cout << "invalid command" << std::endl;
                    }
                    Order b{std::stoi(args[1]), std::stoi(args[2])};
                    buys.push_back(b);
                    break;
                }
                case Command::Sell:
                {
                    if (args.size() != 3) 
                    {
                        std::cout << "invalid command" << std::endl;
                    }
                    Order s{std::stoi(args[1]), std::stoi(args[2])};
                    sells.push_back(s);
                    break;
                }
                case Command::List:
                    std::cout << "BUYS:" << std::endl;
                    for (const auto& [price, shares] : buys) 
                    {
                         std::cout << "[" << price << ", " << shares << "]" << std::endl;
                    }
                    std::cout << "SELLS:" << std::endl;
                    for (const auto& [price, shares] : sells) 
                    {
                        std::cout << "[" << price << ", " << shares << "]" << std::endl;
                    }
            }
        } 
        else 
        {
            std::cout << "invalid command" << std::endl;
        }
    }
    
    return 0;
}


