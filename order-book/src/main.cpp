#include <stdio.h>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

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

    int price{};
    int shares{};
    while (true) 
    {
        std::sort(buys.begin(), buys.end(),
                  [](const Order& a, const Order& b)
                  {
                    return a.price > b.price; // Descending 
                  });
        std::sort(sells.begin(), sells.end(),
                  [](const Order& a, const Order& b)
                  {
                    return a.price < b.price; // Ascending 
                  });
        std::getline(std::cin, line);
        std::istringstream stream(line);

        std::vector<std::string> args;
        std::string command;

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
                        continue;
                    }
                    try {
                        price = std::stoi(args[1]);  
                        shares = std::stoi(args[2]);  
                    } catch (...) {
                        std::cerr << "price and shares must be integers" << std::endl; 
                        continue;
                    }
                    Order b{price, shares};
                    buys.push_back(b);
                    break;
                }
                case Command::Sell:
                {
                    if (args.size() != 3) 
                    {
                        std::cout << "invalid command" << std::endl;
                        continue;
                    }
                    try {
                        price = std::stoi(args[1]);  
                        shares = std::stoi(args[2]);  
                    } catch (...) {
                        std::cerr << "price and shares must be integers" << std::endl; 
                        continue;
                    }
                    Order s{price, shares};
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


